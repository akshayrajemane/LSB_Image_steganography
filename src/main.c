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
char input_cover_medium_bmp_image_file_name[MAX_FILE_NAME_SIZE] = "image.bmp";
char input_cover_medium_bmp_image_file_path[MAX_PATH_SIZE] = "";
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

int main(int argc, char *argv[])
{
	int encode = 0;
	int decode = 0;
	
	//Find the required command line arguments
	for(int i =0; i<argc; i++)
	{
		//Find encode/decode flag
		if(!strcmp(argv[i], "-encode"))
		{
			encode = 1;
			decode = 0;
		}
	    
		if(!strcmp(argv[i], "-decode"))
		{
			encode = 0;
			decode = 1;
		}
		//----
		
		if(encode)
		{
			//Find ism(input secret message) flag
			if(!strcmp(argv[i], "-ism"))
			{
				//Find the file name after ism flag
				if(i+1 < argc)
				{
					char *ext = strchr(argv[i+1], '.');
					if(ext == NULL)
					{
						printf("Error [main.c] Can not find a file name with proper file extension in given command line arguments.\n");
						return -1;
					}
					else
					{
						if(!strcmp(ext,".txt"))
						{
							strcpy(input_secret_msg_txt_file_name,argv[i+1]);
						}
					}
				}
				else
				{
					printf("Error [main.c] Can not find a required command line arguments.\n");
					return -1;
				}
				//----
			}
			//----
		
			//Find icm (input cover medium) flag
			if(!strcmp(argv[i], "-icm"))
			{
				//Find the file name after icm flag
				if(i+1 < argc)
				{
					char *ext = strchr(argv[i+1], '.');
					if(ext == NULL)
					{
						printf("Error [main.c] Can not find a file name with proper file extension in given command line arguments.\n");
						return -1;
					}
					else
					{
						if(!strcmp(ext,".jpg") || !strcmp(ext,".png") || !strcmp(ext,".jpeg") || !strcmp(ext,".bmp"))
						{
							strcpy(input_cover_medium_bmp_image_file_name, argv[i+1]);
						}
					}
				}
				else
				{
					printf("Error [main.c] Can not find a required command line arguments.\n");
					return -1;
				}
				//----
			}
			//----
		}
		
		if(decode)
		{
			//Find iso (input stego object) flag 
			if(!strcmp(argv[i], "-iso"))
			{
				//Find the file name after iso flag
				if(i+1 < argc)
				{
					char *ext = strchr(argv[i+1], '.');
					if(ext == NULL)
					{
						printf("Error [main.c] Can not find a file name with proper file extension in given command line arguments.\n");
						return -1;
					}
					else
					{
						if(!strcmp(ext,".jpg") || !strcmp(ext,".png") || !strcmp(ext,".jpeg") || !strcmp(ext,".bmp"))
						{
							strcpy(input_stego_object_file_name, argv[i+1]);
						}
					}
				}
				else
				{
					printf("Error [main.c] Can not find a required command line arguments.\n");
					return -1;
				}
				//----
			}
			//----
			
			//Find osm (output secret message) flag
			if(!strcmp(argv[i], "-osm"))
			{
				//Find the file name after osm flag
				if(i+1 < argc)
				{
					char *ext = strchr(argv[i+1], '.');
					if(ext == NULL)
					{
						printf("Error [main.c] Can not find a file name with proper file extension in given command line arguments.\n");
						return -1;
					}
					else
					{
						if(!strcmp(ext,".txt"))
						{
							strcpy(output_secret_msg_txt_file_name, argv[i+1]);
						}
					}
				}
				else
				{
					printf("Error [main.c] Can not find a required command line arguments.\n");
					return -1;
				}
				//----
			}
			//----
		}
		
	}
	//----
	
	init();
	
	if(encode)
	{
		get_new_header_from_bmp_image_file(input_cover_medium_bmp_image_file_path, &cover_medium_bmp_new_header);
		if(cover_medium_bmp_new_header.file_header.bfType == 0x4D42)
		{
			log_info(get_time_stamp(start_time_s,start_time_ns), "main.c", "Valid BMP file.");
			check_cover_medium_image_file_ok();
			if(encode_secret_message_data(input_secret_msg_txt_file_path, input_cover_medium_bmp_image_file_path))
			{
				log_error(get_time_stamp(start_time_s,start_time_ns), "main.c", "Error encoding secret message data.");
			}
		}
	}
	else if(decode)
	{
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
	}
	else
	{
		printf("Error [main.c] Please provide [-encode/-decode] flag through CLI.\n");
	}
	
	return 0;
}

