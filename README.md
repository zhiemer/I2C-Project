# I2C-Project:  Wifi-Manager
This .exe is a cli-application.
This means it is not a running application, instead you run the .exe with arguments in a terminal (like powershell or cmd) which will then be executed.

Start the application with following command, which will print all available arguments:
```bash
wifi-manager.exe -h
```
```bash
Usage: wifi-manager.exe [OPTION]... [VALUE]
CLI-Tool to manage Wifi-Connections. Select / enumerate Interfaces, Networks or Access-Points.

Arguments:
-h,      --help                                        Lists available options. 
-ei,     --enum-interfaces                             Lists all Wifi-Interfaces and its GUID 
-s,      --scan               [Interface-GUID]         Scan Network and all its Access-Points 
-c,      --connect            [Interface-GUID] [BSSID]
                              [Profile Name]           Connect to an Access-Point 
-dn,     --disconnect-network [Interface-GUID]         Disconnect from current network 
-st,     --status                                      Show current Wi-Fi status 
```

## Constraints
With this .exe you can **connect** (or **disconnect**) to Access-Points. But with a limitation: only known **networks** can be joined. 
This means Windows must have previously established a connection to this network. Only so a `Network-Profile` gets created, which is needed to Connect to an Access-Point.

With the `--scan (-s)` argument, you can list the networks and see if you have `Network-Profiles` for these networks.

Additionally you may also use this .exe only as an windows administrator, since some function might need elevated privileges.

## Conditions
To have the `--scan (-s)` argument work, you have to enable Location-Service in your Windows settings. The correct settings are:
(Settings > Privacy & Security > Location)
1. Location service
2. Let apps access your location
3. Let desktop apps access your location
