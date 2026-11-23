#ifndef DECODE_H
#define DECODE_H

#include "globals.h"

int get_output_secret_message_file_path(const char *file_name, char *output_file_path);
int decode_secret_message_data(const char *secret_msg_file_path, const char *stego_object_file_path);


#endif
