#include <stdio.h>
#include <string.h>

#include "Equipment.h"
#include "SystemState.h"
#include "FileManager.h"
#include "SelfTest.h"

void showMenu(void);

int main(void)
{
    char input[100];
    int running = 1;
    int choice;
	
    if(initializeDevices()==0){
    	printf("Initialization failed.\n");
    	return 1;
	}
    
    while (running)
    {
        showMenu();

        if (readLine(input, sizeof(input)) == 0)
        {
            break;
        }
        if (strcmp(input,"1")==0){
        	choice = 1;
		}
		else if (strcmp(input,"2")==0){
			choice = 2;
		}
		else if (strcmp(input,"3")==0){
			choice = 3;
		}
		else if (strcmp(input,"4")==0){
			choice = 4;
		}
		else if(strcmp(input,"5")==0){
			choice = 5;
		}
		else if(strcmp(input,"6")==0){
			choice = 6;
		}
		else if(strcmp(input,"7")==0){
			choice = 7;
		}
		else if(strcmp(input,"8")==0){
			choice = 8;
		}
		else if(strcmp(input,"9")==0){
			choice = 9;
		}
		else if(strcmp(input,"10")==0){
			choice = 10;
		}
		else if(strcmp(input,"11")==0){
			choice = 11;
		}
		else if(strcmp(input,"12")==0){
			choice = 12;
		}
		else if(strcmp(input,"13")==0){
			choice = 13;
		}
		else if(strcmp(input,"14")==0){
			choice = 14;
		}
		else if(strcmp(input,"15")==0){
			choice = 15;
		}
		else if(strcmp(input,"16")==0){
			choice = 16;
		}
		else{
			choice = 0;
		}
		
        switch (choice)
		{
		    case 1:
		        runTest();
		        break;
		    case 2:
		        showReport();
		        break;
		    case 3:
		        searchDevice();
		        break;
		    case 4:
		        running = 0;
		        printf("Exit\n");
		        break;
		    case 5:
		    	updateDeviceMenu();
		    	break;
			case 6:
				showDataAnalysis();
				break;
			case 7:
				addDeviceMenu();
				break;
			case 8:
				deleteDeviceMenu();
				break;
			case 9:
				showAllDeviceStatus();
				break;
			case 10:
				showSystemState();
				break;
			case 11:
				resetSystemState();
				break;
			case 12:
				saveDeviceMenu();
				break;
			case 13:
				loadDeviceMenu();
				break;
			case 14:
				exportReportMenu();
				break;
			case 15:
				automaticTestWorkflow();
				break;
			case 16:
				runSelfTest();
				break;
		    default:
		        printf("Invalid Option\n");
		        break;
		}
    }
	releaseDevices();
			
    printf("System closed.\n");

    return 0;
}

void showMenu(void)
{
    printf("===== Equipment Test System V1.7=====\n\n");
    printf("Current State: %s\n",
       getStateName(system_state));
    printf("1. Run Equipment Test\n");
    printf("2. Show Test Report\n");
    printf("3. Search Device\n");
    printf("4. Exit\n");
    printf("5. Update Device Parameters\n");
    printf("6. Equipment Data Analysis\n");
    printf("7. Add New Device\n");
    printf("8. Delete Device\n");
    printf("9. Show Device Status\n");
    printf("10. Show System State\n");
	printf("11. Reset System State\n");
	printf("12. Save Devices to CSV\n");
	printf("13. Load Devices from CSV\n");
	printf("14. Export Test Report\n");
	printf("15. Automatic Test Workflow\n");
	printf("16. Run Software Self-Test\n");
    printf("Please select an option:\n");
}

