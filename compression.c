
#include <gelf.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <strings.h>

// PROJECT2: A FILE COMPRESSOR

char *codes[256] = {0};

typedef struct H_tree
{
    int c_byte;
    int frequency;
    struct H_tree *left;
    struct H_tree *right;
} H_tree;
int smallest_index = 999999998;
int s_smallest_index = 999999999;

void free_codes(char *codes[256]);
void generate_code(char *path, H_tree *node, int depth);
void free_tree(H_tree *node);

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        printf("incorrect format, please enter: ./compression <FLAGS( -d , -c )> <filename>\n");
        return 1;
    }

    if (strcmp(argv[1], "-c") == 0)
    {

        char path[256] = {0};

        H_tree *h_tree[256];
        H_tree *active_nodes[256];

        int active_count = 0;

        for (int j = 0; j < 256; j++)
        {
            h_tree[j] = malloc(sizeof(H_tree));
            h_tree[j]->c_byte = j;
            h_tree[j]->frequency = 0;
            h_tree[j]->left = NULL;
            h_tree[j]->right = NULL;
        }

        FILE *c_target = fopen(argv[2], "rb");
        FILE *c_compressed = fopen("compress.bin", "wb");
        char header[4] = {'H', 'U', 'F', '1'};
        fwrite(&header, sizeof(char), 4, c_compressed);

        if (c_target == NULL)
        {
            printf("error opening file\n");
            return 1;
        }

        int byte;

        while ((byte = fgetc(c_target)) != EOF)
        {
            h_tree[byte]->frequency++;
        }
        for (int i = 0; i < 256; i++)
        {
            uint32_t frequency = h_tree[i]->frequency;
            fwrite(&frequency, sizeof(uint32_t), 1, c_compressed);
        }
        printf("========== BYTE FREQUENCY REPORT ==========\n");
        printf("Character    Byte Value    Frequency\n");
        printf("-----------------------------------------\n");

        for (int i = 0; i < 256; i++)
        {
            if (h_tree[i]->frequency != 0)
            {
                active_nodes[active_count] = h_tree[i];
                active_count++;

                if (i == 32)
                {
                    printf("(space)          %i            %i\n",
                           i, h_tree[i]->frequency);
                }
                else
                {
                    printf("%c              %i            %i\n",
                           (char)i, i, h_tree[i]->frequency);
                }
            }
            else
            {
                free(h_tree[i]);
            }
        }

        while (active_count > 1)
        {
            smallest_index = 0;
            s_smallest_index = 1;

            for (int i = 1; i < active_count; i++)
            {
                if (active_nodes[i]->frequency < active_nodes[smallest_index]->frequency)
                {
                    s_smallest_index = smallest_index;
                    smallest_index = i;
                }
                else if (active_nodes[i]->frequency < active_nodes[s_smallest_index]->frequency)
                {
                    s_smallest_index = i;
                }
            }

            H_tree *parent = malloc(sizeof(H_tree));
            if (parent == NULL)
            {
                perror("malloc");
                fclose(c_target);
                return 1;
            }
            parent->c_byte = -1;
            parent->frequency = active_nodes[smallest_index]->frequency +
                                active_nodes[s_smallest_index]->frequency;
            parent->right = active_nodes[smallest_index];
            parent->left = active_nodes[s_smallest_index];


            int first = smallest_index;
            int second = s_smallest_index;
            if (first > second)
            {
                int temp = first;
                first = second;
                second = temp;
            }
            active_count--;
            active_nodes[second] = active_nodes[active_count];
            active_count--;
            active_nodes[first] = active_nodes[active_count];
            active_nodes[active_count] = parent;
            active_count++;

            printf("frequency of parent %i\n", parent->frequency);
        }

        if (active_count > 0)
        {
            generate_code(path, active_nodes[0], 0);
        }

        rewind(c_target);

        uint8_t output = 0;
        int bit;
        int bit_count = 0;

        while ((byte = fgetc(c_target)) != EOF)
        {
            printf("%s", codes[byte]);

            for (int i = 0; i < strlen(codes[byte]); i++)
            {
                int bit = codes[byte][i] - '0';
                output = output << 1 | bit;

                bit_count++;

                if (bit_count == 8)
                {
                    fwrite(&output, sizeof(uint8_t), 1, c_compressed);
                    output = 0;
                    bit_count = 0;
                }
            }

        }
        if (bit_count > 0)
        {
            output <<= (8 - bit_count);
            fwrite(&output, sizeof(uint8_t), 1, c_compressed);
        }
        printf("\n");

        if (active_count > 0)
        {
            free_tree(active_nodes[0]);
        }

        fclose(c_target);
        fclose(c_compressed);
        free_codes(codes);
    }
    else if (strcmp(argv[1], "-d") == 0)
    {
        H_tree  *h_tree[256];
        H_tree *active_nodes[256];
        int active_count = 0;
        char header[4];

        FILE *d_target = fopen(argv[2], "rb");
        if (d_target == NULL)
        {
            perror("ERROR OPENING FILE\n");
            return 1;
        }
        if (fread(&header, sizeof(char), 4, d_target) != 4)
        {
            printf("Error: incomplete file header\n");
            fclose(d_target);
            return 1;
        }

        if (memcmp(header, "HUF1", 4) != 0)
        {
            printf("ERROR: invalid file format\n");
            fclose(d_target);
            return 1;
        }
        uint32_t frequencies[256];
        if (fread(frequencies, sizeof(uint32_t), 256, d_target) != 256)
        {
            printf("ERROR: incomplete frequency table\n");
            fclose(d_target);
            return 1;
        }
        for (int j = 0; j < 256; j++)
        {
            if (frequencies[j] == 0)
            {
                h_tree[j] = NULL;

                continue;
            }

            h_tree[j] = malloc(sizeof(H_tree));
            if (h_tree[j] == NULL)
            {
                perror("malloc");
                fclose(d_target);
                return 1;
            }
            h_tree[j]->c_byte = j;
            h_tree[j]->frequency = frequencies[j];
            h_tree[j]->left = NULL;
            h_tree[j]->right = NULL;

            active_nodes[active_count] = h_tree[j];
            active_count++;
        }

        while (active_count > 1)
        {
            smallest_index = 0;
            s_smallest_index = 1;

            for (int i = 1; i < active_count; i++)
            {
                if (active_nodes[i]->frequency < active_nodes[smallest_index]->frequency)
                {
                    s_smallest_index = smallest_index;
                    smallest_index = i;
                }
                else if (active_nodes[i]->frequency < active_nodes[s_smallest_index]->frequency)
                {
                    s_smallest_index = i;
                }
            }

            H_tree *parent = malloc(sizeof(H_tree));
            if (parent == NULL)
            {
                perror("malloc");
                fclose(d_target);
                return 1;
            }
            parent->c_byte = -1;
            parent->frequency = active_nodes[smallest_index]->frequency +
                                active_nodes[s_smallest_index]->frequency;
            parent->right = active_nodes[smallest_index];
            parent->left = active_nodes[s_smallest_index];



            int first = smallest_index;
            int second = s_smallest_index;
            if (first > second)
            {
                int temp = first;
                first = second;
                second = temp;
            }
            active_count--;
            active_nodes[second] = active_nodes[active_count];
            active_count--;
            active_nodes[first] = active_nodes[active_count];
            active_nodes[active_count] = parent;
            active_count++;

            printf("frequency of parent %i\n", parent->frequency);

        }
        H_tree *root = NULL;

        if (active_count > 0)
        {
            root = active_nodes[0];
        }
        uint64_t original_size = 0;

        for (int i = 0; i < 256; i++)
        {
            original_size += frequencies[i];
        }
        FILE *d_output = fopen("decompressed.bin", "wb");
        if (d_output == NULL)
        {
            perror("ERROR OPENING FILE\n");
        }
        H_tree *current = root;
        uint64_t decoded_count = 0;
        int com_byte = 0;
        while (decoded_count < original_size)
        {
            int com_byte = fgetc(d_target);

            if (com_byte == EOF)
            {
                printf("ERROR: compressed data ended prematurely\n");
                break;
            }

            for (int i = 7; i >= 0; i--)
            {
                int bit = (com_byte >> i) & 1;

                if (bit == 0)
                {
                    current = current->left;
                }
                else
                {
                    current = current->right;
                }

                if (current == NULL)
                {
                    printf("ERROR: invalid compressed data\n");
                    break;
                }

                if (current->left == NULL && current->right == NULL)
                {
                    fputc(current->c_byte, d_output);
                    decoded_count++;

                    current = root;

                    if (decoded_count == original_size)
                    {
                        break;
                    }
                }
            }

            if (current == NULL)
            {
                break;
            }
        }
        if (root != NULL)
        {
            free_tree(root);
        }
        fclose(d_target);
        fclose(d_output);
    }
    else
    {
        printf("incorrect flag: -c(compression) -d(decompression) \n");
    }
}


void generate_code(char *path, H_tree *node, int depth)
{
    if (node->right == NULL && node->left == NULL)
    {
        path[depth] = '\0';
        printf("%s %c\n", path, node->c_byte);

        codes[node->c_byte] = malloc(depth + 1);
        strcpy(codes[node->c_byte], path);
    }
    else
    {
        path[depth] = '0';
        generate_code(path, node->left, depth + 1);

        path[depth] = '1';
        generate_code(path, node->right, depth + 1);
    }
}

void free_tree(H_tree *node)
{
    if (node == NULL)
    {
        return;
    }

    if (node->right != NULL)
    {
        free_tree(node->right);
    }

    if (node->left != NULL)
    {
        free_tree(node->left);
    }

    free(node);
}

void free_codes(char *codes[256])
{
    for (int i = 0; i < 256; i++)
    {
        if (codes[i] != NULL)
        {
            free(codes[i]);
        }
    }
}
