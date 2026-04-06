
*Overview*

Start a set of tpfnet processes, often on separate hosts or nodes.

You can then run tpfnet again in client mode. Commands include assigning Node ID's, followed by *send* commands to place various content at a node.

*Background*

*Firewall / UPnP*

Before proceeding, it is recommended to have UPnP *enabled* on your router.
This often requires logging into the routers web interface with a login/pass.

```console
sudo apt install miniupnpc
```

Adding a port forwarding:

```console
upnpc -l
hostname -I
upnpc -a 192.168.1.x 5000 5000 TCP
```

If you have a firewall in place on your PC, be sure to allow through the IP and Port being specified to the tfpnet command.

*Configuring*

See the nodelist-template.csv file for how each Node ID corresponds to a hostname and port.

```console
cp nodelist-template.csv nodelist.csv
# Edit nodelist.csv
```

*Cache Directory*

By default, the following directories are used:

```console
mkdir -p ~/.config/tpfnet ~/.cache/tpfnet
```

Crucially, the cache directory can be overridden on the command line.
You could set this to a dedicated file system with ample storage.

*Usage*

```console
./tpfnet -n 600 -b hostname:5000
```

*Command Line Options*

-n <Node ID>
-b <Bind HostName : Bind Port>
-e <Script Statement>
-c <Cache Directory>

*Client Commands*

Assign a Node ID to the remote address:

```console
./tpfnet -n 1000 -b "hostname:5000" -e "ASSIGN hostname2:5001"
```

hostname2:5001 needs to be found in the nodelist.csv

Deliver a text message to the remote address, using SEND.

```console
./tpfnet -n 1000 -b "hostname:5000" -e "SEND 800 texts text5.txt"
```

*Multiple commands* can be run on the remote node, using the script functionality.
Place all the commands into a *scripts* file, and send it to the node.
Follow this with another command to have it run each statement in the file.

```console
./tpfnet -n 1000 -b "hostname:5000" -e "SEND 800 scripts script2.txt"
./tpfnet -n 1000 -b "hostname:5000" -e "EXEC 800 scripts script2.txt"
```

*Links*



