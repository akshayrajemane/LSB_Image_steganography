#include "globals.h"
#include "process_input.h"
#include "encode.h"
#include "decode.h"

//Global Variables
double start_time_s;
double start_time_ns;

char input_secret_msg_txt_file_name[MAX_FILE_NAME_SIZE] = "msg.txt";
char input_secret_msg_txt_file_path[MAX_PATH_SIZE] = "";
char output_secret_msg_txt_file_name[MAX_FILE_NAME_SIZE] = "msg.txt";
char output_secret_msg_txt_file_path[MAX_PATH_SIZE] = "";
char cover_medium_bmp_image_file_name[MAX_FILE_NAME_SIZE] = "image.bmp";
char cover_medium_bmp_image_file_path[MAX_PATH_SIZE] = "";
char input_stego_object_file_name[MAX_FILE_NAME_SIZE] = "image.bmp";
char input_stego_object_file_path[MAX_PATH_SIZE] = "";

bmp_bit_map_new_header cover_medium_bmp_new_header;
bmp_bit_map_new_header stego_object_bmp_new_header;

	
void init()
{
	get_time(&start_time_s, &start_time_ns);
	create_log_file();
	get_input_file_paths_from_file_names();
}

int main()
{
	init();
	
	get_new_header_from_bmp_image_file(cover_medium_bmp_image_file_path, &cover_medium_bmp_new_header);
	if(cover_medium_bmp_new_header.file_header.bfType == 0x4D42)
	{
		log_info(get_time_stamp(start_time_s,start_time_ns), "main.c", "Valid BMP file.");
		check_cover_medium_image_file_ok();
		if(encode_secret_message_data(input_secret_msg_txt_file_path, cover_medium_bmp_image_file_path))
		{
			log_error(get_time_stamp(start_time_s,start_time_ns), "main.c", "Error encoding secret message data.");
		}
	}
	
	get_new_header_from_bmp_image_file(input_stego_object_file_path, &stego_object_bmp_new_header);
	if(stego_object_bmp_new_header.file_header.bfType == 0x4D42)
	{
		log_info(get_time_stamp(start_time_s,start_time_ns), "main.c", "Valid BMP file.");
		if(get_output_secret_message_file_path(output_secret_msg_txt_file_name, output_secret_msg_txt_file_path))
		{
			log_error(get_time_stamp(start_time_s,start_time_ns), "main.c", "Error getting secret message file path.");
		}
		
		if(decode_secret_message_data(output_secret_msg_txt_file_path, input_stego_object_file_path))
		{
			log_error(get_time_stamp(start_time_s,start_time_ns), "main.c", "Error decoding secret message data.");
		}
	}
	
	return 0;
}

