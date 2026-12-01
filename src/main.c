#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]){

    //wenn input weniger als 2 arguments
    if(argc != 2){
        fputs("Aufruf: wifi-manager <help | scan>", stderr);
        return 1;
    }

    //0 enthält den namen : wifi-manager : 1 den command : help | scan
    const char *command = argv[1];

    //strcmp liefert 0 wenn beide texte 1:1 gleich sind
    if(strcmp(command, "help") == 0){
        puts("help => Hilfe anzeigen");
        puts("scan => Scan-Befehl testen");
    } else if(strcmp(command, "scan") == 0){
        //wlan scan aufrufen später
        puts("Scan-Befehl erkannt");
    } else{
        fprintf(stderr, "Unbekannter Befehl: %s \n", command);
        return 1;
    }

    return 0;
}