#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int initial_count, final_count;
  int fd;
  char buffer[100];
  
  // Get initial read count
  initial_count = getreadcount();
  printf("Initial read count: %d\n", initial_count);
  
  // Create a test file with some content
  fd = open("testfile.txt", 0x200 | 0x002); // O_CREATE | O_RDWR
  if(fd < 0) {
    printf("Failed to create test file\n");
    exit(1);
  }
  
  // Write some test data
  char test_data[100];
  for(int i = 0; i < 100; i++) {
    test_data[i] = 'A' + (i % 26);
  }
  write(fd, test_data, 100);
  close(fd);
  
  // Now read the file to trigger read count increment
  fd = open("testfile.txt", 0); // O_RDONLY
  if(fd < 0) {
    printf("Failed to open test file for reading\n");
    exit(1);
  }
  
  // Read 100 bytes
  int bytes_read = read(fd, buffer, 100);
  close(fd);
  
  if(bytes_read != 100) {
    printf("Expected to read 100 bytes, but read %d bytes\n", bytes_read);
    exit(1);
  }
  
  // Get final read count
  final_count = getreadcount();
  printf("Final read count: %d\n", final_count);
  
  // Verify the increase
  int increase = final_count - initial_count;
  printf("Increase in read count: %d\n", increase);
  
  if(increase >= 100) {
    printf("SUCCESS: Read count increased by at least 100 bytes\n");
  } else {
    printf("ERROR: Read count increase (%d) is less than expected (100)\n", increase);
  }
  
  // Clean up
  unlink("testfile.txt");
  
  exit(0);
}