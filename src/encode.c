#include "encode.h"

void get_secret_msg_info(const char *file_name, secret_msg_info_header *header)
{
	strcpy(header->magic_string, "#*");
	
	char *extension = strchr(file_name, '.');
	header->file_extension_length = (int)strlen(extension);
	
	strcpy(header->file_extension, extension);
	
	header->secret_msg_data_size = get_file_size(file_name);
}

int get_output_stego_object_file_path(const char *file_name, char *output_file_path)
{
	char *relative_path;
	char *ext = strchr(file_name, '.');

	if(ext == NULL)
	{
		log_error(get_time_stamp(start_time_s,start_time_ns), "encode.c", "Error, finding the file type.");
		return -1;
	}
	else
	{
		if(!strcmp(ext,".jpg") || !strcmp(ext,".png") || !strcmp(ext,".jpeg") || !strcmp(ext,".bmp"))
		{
			if(WIN32_OS || WIN64_OS)
			{
				relative_path = "\\out\\stego_object\\img\\";
			}
	
			if(LIN_OS)
			{
				relative_path = "/out/stego_object/img/";
			}
		}
		else
		{
			log_warning(get_time_stamp(start_time_s,start_time_ns), "encode.c", "Unknown file type.");
			return -1;
		}
	}
	
	if(getcwd(output_file_path, MAX_PATH_SIZE) == NULL)
	{
		log_error(get_time_stamp(start_time_s,start_time_ns), "encode.c", "Error, getting the current working directory path.");
		return -1;
	}
	else
	{
		strcat(output_file_path, relative_path);
		strcat(output_file_path, file_name);
		return 0;
	}		
	
}

int encode_secret_message_data(const char *secret_msg_file_path, const char *cover_medium_file_path)
{
	secret_msg_info_header info_header;
	
	get_secret_msg_info(secret_msg_file_path, &info_header);
	
	
	//Open secret message file in read-binary  mode
	FILE *secret_msg_fptr = fopen(secret_msg_file_path, "rb");
	if(secret_msg_fptr == NULL)
	{
		log_error(get_time_stamp(start_time_s,start_time_ns), "encode.c", "Error opening secret message file.");
		return -1;
	}
	//----
	
	//Open cover medium file in read-binary mode.
	FILE *cover_medium_fptr = fopen(cover_medium_file_path, "rb");
	if(cover_medium_fptr == NULL)
	{
		log_error(get_time_stamp(start_time_s,start_time_ns), "encode.c", "Error opening cover medium image file.");
		return -1;
	}
	//----
	
	//Create a outupt file path from input file name for stego object file 
	char stego_object_file_path[MAX_PATH_SIZE];
	char file_name[MAX_FILE_NAME_SIZE]; 
	
	if(WIN32_OS || WIN64_OS)
	{
		char *f_name = strrchr(cover_medium_file_path, '\\');
		if(f_name == NULL)
		{
			log_error(get_time_stamp(start_time_s,start_time_ns), "encode.c", "Error, finding the file name.");
			return -1;
		}
		f_name++;
		strcpy(file_name, f_name);
	}
	
	if(LIN_OS)
	{
		char *f_name = strrchr(cover_medium_file_path, '/');
		if(f_name == NULL)
		{
			log_error(get_time_stamp(start_time_s,start_time_ns), "encode.c", "Error, finding the file name.");
			return -1;
		}
		f_name++;
		strcpy(file_name, f_name);
	}
	
	if(get_output_stego_object_file_path(file_name, stego_object_file_path))
	{
		log_error(get_time_stamp(start_time_s,start_time_ns), "encode.c", "Error getting stego object file path.");
		return -1;
	}
	//----
	
	//Create & Open stego object file in write-binary mode.
	FILE *stego_object_fptr = fopen(stego_object_file_path, "wb");
	if(stego_object_fptr == NULL)
	{
		log_error(get_time_stamp(start_time_s,start_time_ns), "encode.c", "Error creating stego object file.");
		return -1;
	}
	//----
	
	//For image cover medium file
	//Write initial data from cover medium file to stego object file as it is till the actual pixel data appears
	int pixel_image_data_offset = cover_medium_bmp_new_header.file_header.bfOffBits;
	uint8_t buffer[pixel_image_data_offset];

	if(fread(&buffer, sizeof(buffer), 1, cover_medium_fptr) == 1)
	{
		log_info(get_time_stamp(start_time_s,start_time_ns), "encode.c", "Successfully read the %lld bytes of infomation from cover medium file.", sizeof(buffer));
	}	
	if(fwrite(&buffer, sizeof(buffer), 1, stego_object_fptr) == 1)
	{
		log_info(get_time_stamp(start_time_s,start_time_ns), "encode.c", "Successfully write the %lld bytes of infomation to stego object file.", sizeof(buffer));
	}
	//----

	//Create a byte buffer and set it with secret message info data
	uint8_t byte_buff_arr[18];
	
	byte_buff_arr[0] = info_header.magic_string[0];
	byte_buff_arr[1] = info_header.magic_string[1];
	
	//Big Endian format
	byte_buff_arr[2] = (uint8_t)((info_header.file_extension_length >> 24) & 0xFF);
	byte_buff_arr[3] = (uint8_t)((info_header.file_extension_length >> 16) & 0xFF);
	byte_buff_arr[4] = (uint8_t)((info_header.file_extension_length >> 8) & 0xFF);
	byte_buff_arr[5] = (uint8_t)((info_header.file_extension_length) & 0xFF);

	byte_buff_arr[6] = info_header.file_extension[0];
	byte_buff_arr[7] = info_header.file_extension[1];
	byte_buff_arr[8] = info_header.file_extension[2];
	byte_buff_arr[9] = info_header.file_extension[3];
	
	//Big Endian format
	byte_buff_arr[10] = (uint8_t)((info_header.secret_msg_data_size >> 56) & 0xFF);
	byte_buff_arr[11] = (uint8_t)((info_header.secret_msg_data_size >> 48) & 0xFF);
	byte_buff_arr[12] = (uint8_t)((info_header.secret_msg_data_size >> 40) & 0xFF);
	byte_buff_arr[13] = (uint8_t)((info_header.secret_msg_data_size >> 32) & 0xFF);
	byte_buff_arr[14] = (uint8_t)((info_header.secret_msg_data_size >> 24) & 0xFF);
	byte_buff_arr[15] = (uint8_t)((info_header.secret_msg_data_size >> 16) & 0xFF);
	byte_buff_arr[16] = (uint8_t)((info_header.secret_msg_data_size >> 8) & 0xFF);
	byte_buff_arr[17] = (uint8_t)((info_header.secret_msg_data_size) & 0xFF);
	//----
	
	//Embed the secret message info data from byte buffer to stego object file
	log_info(get_time_stamp(start_time_s,start_time_ns), "encode.c", "Started writing secret message info header into stego object file.");
	int byte_count = 0;
	int byte_buff_arr_index = 0;
	while(byte_buff_arr_index < 18)
	{
		uint8_t byte_buff_arr_element = byte_buff_arr[byte_buff_arr_index];
		byte_buff_arr_index++;
		for(int count=0; count<8; count++)
		{
			uint8_t temp_byte_buff;
			if(fread(&temp_byte_buff, sizeof(temp_byte_buff), 1, cover_medium_fptr) == 1)
			{
				if((byte_buff_arr_element & 0x01) == 0x01) //If bit set
				{
					temp_byte_buff = (temp_byte_buff | 0x01); //set bit
				}
				else //If bit clear
				{
					temp_byte_buff = (temp_byte_buff & 0xFE); //clear bit
				}
			
				if(fwrite(&temp_byte_buff, sizeof(temp_byte_buff), 1, stego_object_fptr) == 1)
				{
					//Supressed this as it floods the log file
					//log_info(get_time_stamp(start_time_s,start_time_ns), "encode.c", "Successfully write the %lld bytes of infomation to stego object file.", sizeof(temp_byte_buff));
					byte_count++;
				}
			
				byte_buff_arr_element = byte_buff_arr_element >> 1;
					
			}
		}
	}
	log_info(get_time_stamp(start_time_s,start_time_ns), "encode.c", "Successfully write the %lld bytes of secret message info into stego object file.", byte_count);
	log_info(get_time_stamp(start_time_s,start_time_ns), "encode.c", "Finished writing secret message info header into stego object file.");	
	//----
	
	//Embed the actual secter message data from secet message file to stego object file
	uint8_t byte_buff;
	while(fread(&byte_buff, sizeof(byte_buff), 1, secret_msg_fptr) == 1)
	{
		for(int count=0; count<8; count++)
		{
			uint8_t temp_byte_buff;
			if(fread(&temp_byte_buff, sizeof(temp_byte_buff), 1, cover_medium_fptr) == 1)
			{
				if((byte_buff & 0x01) == 0x01) //If bit set
				{
					temp_byte_buff = (temp_byte_buff | 0x01); //set bit
				}
				else //If bit clear
				{
					temp_byte_buff = (temp_byte_buff & 0xFE); //clear bit
				}
			
				if(fwrite(&temp_byte_buff, sizeof(temp_byte_buff), 1, stego_object_fptr) == 1)
				{
					//Supressed this as it floods the log file
					//log_info(get_time_stamp(start_time_s,start_time_ns), "encode.c", "Successfully write the %lld bytes of infomation to stego object file.", sizeof(temp_byte_buff));
					byte_count++;
				}
			
				byte_buff = byte_buff >> 1;
					
			}
		}
	}
	
	log_info(get_time_stamp(start_time_s,start_time_ns), "encode.c", "Successfully write the %lld bytes of secret message data into stego object file.", byte_count);
	log_info(get_time_stamp(start_time_s,start_time_ns), "encode.c", "Secret message data encoded into cover medium image file.");
	fclose(secret_msg_fptr);
	//----
	
	//Wrtie the remaining bytes of image pixel data as it is from cover medium file to stego object file
	uint8_t buff;
	while(fread(&buff, sizeof(buff), 1, cover_medium_fptr) == 1)
	{
		if(fwrite(&buff, sizeof(buff), 1, stego_object_fptr) == 1)
		{
			//Supressed this as it floods the log file
			//log_info(get_time_stamp(start_time_s,start_time_ns), "encode.c", "Successfully write the %lld bytes of infomation to stego object file.", sizeof(buff));
			byte_count++;
		}
	}
	log_info(get_time_stamp(start_time_s,start_time_ns), "encode.c", "Successfully write the %lld bytes of infomation to stego object file.", byte_count);
	fclose(cover_medium_fptr);
	fclose(stego_object_fptr);
	//----
	
	return 0;

}
