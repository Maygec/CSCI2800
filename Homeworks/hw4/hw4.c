#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

typedef struct
{
    int sockfd;
    struct sockaddr_in client_addr;
    socklen_t client_len;
    char mode;
    // 'E' or 'D'
    char *msg;
    // payload (without leading mode byte)
    size_t msg_len;
} DatagramTask;

// Function to parse port
int parse_port(const char *s, unsigned short *out_port)
{
    if (s == NULL)
        return 0;
    char *end = NULL;
    long val = strtol(s, &end, 10);

    if (end == s || *end != '\0')
        return 0;

    if (val < 1 || val > 65535)
        return 0;

    *out_port = (unsigned short)val;

    return 1;
}

// Functions for the letter part
int is_alpha(char c)
{
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

char shift_alpha_forward_3(char c)
{
    if (c >= 'A' && c <= 'Z')
    {
        int off = (int)(c - 'A');
        off = (off + 3) % 26;
        return (char)('A' + off);
    }

    if (c >= 'a' && c <= 'z')
    {
        int off = (int)(c - 'a');
        off = (off + 3) % 26;
        return (char)('a' + off);
    }

    return c;
}

char shift_alpha_backward_3(char c)
{
    if (c >= 'A' && c <= 'Z')
    {
        int off = (int)(c - 'A');
        off = (off - 3);

        while (off < 0)
            off += 26;

        return (char)('A' + (off % 26));
    }

    if (c >= 'a' && c <= 'z')
    {
        int off = (int)(c - 'a');
        off = (off - 3);

        while (off < 0)
            off += 26;

        return (char)('a' + (off % 26));
    }

    return c;
}

// Functions to get encoded message
size_t compute_encode_len(const char *in, size_t n)
{
    const char *p = in;
    size_t remain = n;
    size_t out_len = 0;

    while (remain > 0)
    {
        char c = *p;
        if (c == '\n')
        {
            out_len += 5;
        }

        else if (c == ' ')
        {
            out_len += 1;
        }

        else if (c == '\t')
        {
            out_len += 5;
        }

        else if (c >= '0' && c <= '9')
        {
            out_len += 3;
        }

        else if (is_alpha(c))
        {
            out_len += 1;
        }

        else
        {
            out_len += 1;
        }

        ++p;
        --remain;
    }
    return out_len;
}

void encode_into(const char *in, size_t n, char *out)
{
    const char *p = in;
    size_t remain = n;
    char *q = out;

    while (remain > 0)
    {
        char c = *p;

        if (c == '\n')
        {
            *q = '%';
            ++q;
            *q = '%';
            ++q;
            *q = '%';
            ++q;
            *q = '%';
            ++q;
            *q = '%';
            ++q;
        }

        else if (c == ' ')
        {
            *q = '.';
            ++q;
        }

        else if (c == '\t')
        {
            *q = '.';
            ++q;
            *q = '.';
            ++q;
            *q = '|';
            ++q;
            *q = '.';
            ++q;
            *q = '.';
            ++q;
        }

        else if (c >= '0' && c <= '9')
        {
            *q = c;
            ++q;
            *q = '#';
            ++q;
            *q = c;
            ++q;
        }

        else if (is_alpha(c))
        {
            char s = shift_alpha_forward_3(c);
            *q = s;
            ++q;
        }

        else
        {
            *q = c;
            ++q;
        }

        ++p;
        --remain;
    }
}

// Functions to get decoded message
size_t compute_decode_len(const char *in, size_t n)
{
    const char *p = in;
    size_t remain = n;
    size_t out_len = 0;

    while (remain > 0)
    {
        if (remain >= 5 &&
            *p == '%' && *(p + 1) == '%' && *(p + 2) == '%' &&
            *(p + 3) == '%' && *(p + 4) == '%')
        {
            out_len += 1;
            p += 5;
            remain -= 5;
            continue;
        }

        if (remain >= 5 &&
            *p == '.' && *(p + 1) == '.' && *(p + 2) == '|' &&
            *(p + 3) == '.' && *(p + 4) == '.')
        {
            out_len += 1;
            p += 5;
            remain -= 5;
            continue;
        }

        if (remain >= 3 &&
            *p >= '0' && *p <= '9' &&
            *(p + 1) == '#' &&
            *(p + 2) == *p)
        {
            out_len += 1;
            p += 3;
            remain -= 3;
            continue;
        }

        out_len += 1;
        ++p;
        --remain;
    }

    return out_len;
}

void decode_into(const char *in, size_t n, char *out)
{
    const char *p = in;
    size_t remain = n;
    char *q = out;

    while (remain > 0)
    {
        if (remain >= 5 &&
            *p == '%' && *(p + 1) == '%' && *(p + 2) == '%' &&
            *(p + 3) == '%' && *(p + 4) == '%')
        {
            *q = '\n';
            ++q;
            p += 5;
            remain -= 5;
            continue;
        }

        if (remain >= 5 &&
            *p == '.' && *(p + 1) == '.' && *(p + 2) == '|' &&
            *(p + 3) == '.' && *(p + 4) == '.')
        {
            *q = '\t';
            ++q;
            p += 5;
            remain -= 5;
            continue;
        }

        if (remain >= 3 &&
            *p >= '0' && *p <= '9' &&
            *(p + 1) == '#' &&
            *(p + 2) == *p)
        {
            *q = *p;
            ++q;
            p += 3;
            remain -= 3;
            continue;
        }

        char c = *p;
        if (c == '.')
        {
            *q = ' ';
            ++q;
        }

        else if (is_alpha(c))
        {
            char s = shift_alpha_backward_3(c);
            *q = s;
            ++q;
        }

        else
        {
            *q = c;
            ++q;
        }

        ++p;
        --remain;
    }
}

// Process the datagram
void *datagram_worker(void *arg)
{
    DatagramTask *task = (DatagramTask *)arg;

    if (task->mode == 'E')
    {
        fprintf(stdout, "THREAD: Received encode request (%zu bytes)\n", task->msg_len);
        fflush(stdout);
    }

    else
    {
        fprintf(stdout, "THREAD: Received decode request (%zu bytes)\n", task->msg_len);
        fflush(stdout);
    }

    size_t out_payload_len = 0;
    char *out_payload = NULL;

    if (task->mode == 'E')
    {
        out_payload_len = compute_encode_len(task->msg, task->msg_len);
        out_payload = (char *)calloc(out_payload_len, sizeof(char));

        if (out_payload == NULL)
        {
            perror("calloc (encode output)");
            free(task->msg);
            free(task);
            return NULL;
        }

        encode_into(task->msg, task->msg_len, out_payload);
    }

    else
    {
        out_payload_len = compute_decode_len(task->msg, task->msg_len);
        out_payload = (char *)calloc(out_payload_len, sizeof(char));

        if (out_payload == NULL)
        {
            perror("calloc (decode output)");
            free(task->msg);
            free(task);
            return NULL;
        }

        decode_into(task->msg, task->msg_len, out_payload);
    }

    size_t resp_len = 1 + out_payload_len;
    char *resp = (char *)calloc(resp_len + 1, sizeof(char));

    if (resp == NULL)
    {
        perror("calloc (response)");
        free(out_payload);
        free(task->msg);
        free(task);
        return NULL;
    }

    char *rp = resp;
    *rp = task->mode;
    ++rp;

    const char *pp = out_payload;
    size_t remain = out_payload_len;
    while (remain > 0)
    {
        *rp = *pp;
        ++rp;
        ++pp;
        --remain;
    }

    ssize_t sent = sendto(task->sockfd,
                          resp,
                          (int)resp_len,
                          0,
                          (struct sockaddr *)&(task->client_addr),
                          task->client_len);

    if (sent < 0)
    {
        perror("sendto");
    }

    else
    {
        fprintf(stdout, "THREAD: Sent %s response (%zd bytes)\n",
                (task->mode == 'E' ? "encoded" : "decoded"),
                sent - 1);
        fflush(stdout);
    }

    free(resp);
    free(out_payload);
    free(task->msg);
    free(task);

    return NULL;
}

// Signal handling
void shutdown_server(int sig)
{
    if (sig == SIGUSR1)
    {
        printf("MAIN: SIGUSR1 received; shutting down the server...\n");
        fflush(stdout);
        exit(EXIT_SUCCESS);      
    }
}


int main(int argc, char **argv)
{
    if (argc != 2)
    {
        fprintf(stderr, "ERROR: Invalid argument\n");
        fprintf(stderr, "USAGE: ./hw4.out <UDP-server-port>\n");
        return EXIT_FAILURE;
    }

    unsigned short port = 0;
    if (!parse_port(*(argv + 1), &port))
    {
        fprintf(stderr, "ERROR: Invalid argument\n");
        fprintf(stderr, "USAGE: ./hw4.out <UDP-server-port>\n");
        return EXIT_FAILURE;
    }

    signal(SIGINT, SIG_IGN);
    signal(SIGTERM, SIG_IGN);
    signal(SIGUSR2, SIG_IGN);
    signal(SIGUSR1, shutdown_server);

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0)
    {
        perror("socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in servaddr;
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(port);

    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("bind");
        close(sockfd);
        return EXIT_FAILURE;
    }

    fprintf(stdout, "MAIN: UDP server is ready to receive datagrams...\n");
    fflush(stdout);

    while (1)
    {
        size_t buf_size = 65536;
        char *buf = (char *)calloc(buf_size, sizeof(char));
        if (buf == NULL)
        {
            perror("calloc (recv buffer)");
            break;
        }

        struct sockaddr_in clientaddr;
        socklen_t clientlen = (socklen_t)sizeof(clientaddr);
        ssize_t recvd = recvfrom(sockfd,
                                 buf,
                                 (int)buf_size,
                                 0,
                                 (struct sockaddr *)&clientaddr,
                                 &clientlen);

        if (recvd < 0)
        {
            free(buf);
            perror("recvfrom");
            continue;
        }
        if (recvd == 0)
        {
            free(buf);
            continue;
        }

        char *p = buf;
        char mode = *p;
        if (!(mode == 'E' || mode == 'D'))
        {
            fprintf(stderr, "ERROR: Invalid request mode\n");
            free(buf);
            continue;
        }

        size_t payload_len = (recvd > 1) ? (size_t)(recvd - 1) : 0;
        char *payload = NULL;

        if (payload_len > 0)
        {
            payload = (char *)calloc(payload_len, sizeof(char));
            if (payload == NULL)
            {
                perror("calloc (payload)");
                free(buf);
                continue;
            }

            char *dst = payload;
            char *src = p + 1;
            size_t remain = payload_len;
            while (remain > 0)
            {
                *dst = *src;
                ++dst;
                ++src;
                --remain;
            }
        }
        else
        {
            payload = (char *)calloc(1, sizeof(char));
            if (payload == NULL)
            {
                perror("calloc (empty payload)");
                free(buf);
                continue;
            }
        }

        DatagramTask *task = (DatagramTask *)calloc(1, sizeof(DatagramTask));
        if (task == NULL)
        {
            perror("calloc (task)");
            free(payload);
            free(buf);
            continue;
        }

        task->sockfd = sockfd;
        task->client_addr = clientaddr;
        task->client_len = clientlen;
        task->mode = mode;
        task->msg = payload;
        task->msg_len = payload_len;

        pthread_t tid;
        int rc = pthread_create(&tid, NULL, datagram_worker, (void *)task);
        if (rc != 0)
        {
            fprintf(stderr, "pthread_create failed\n");
            free(task->msg);
            free(task);
            free(buf);
            continue;
        }

        pthread_detach(tid);
        free(buf);
    }

    close(sockfd);
    return EXIT_SUCCESS;
}
