# alircd

A lircd written in perl for use with Arduino infrared receivers

Features:

* Read infrared codes from an Arduino and decode them
* pretend to be lircd
* read from a lircd by socket or TCP
* provide input to lircd by socket or TCP
* multiple input and output streams
* config files for remotes in JSON files
* drop privileges while running
* daemonizing
* learning mode that prints the input from the Arduino for you to read

Defaults (can be changed on command line): 

* Serial Arduino device: /dev/alircd
* lirc socket: /var/run/lirc/lircd
* TCP address: 0.0.0.0:8765
* search path for remote definition:
    * /usr/lib/alircd/remotes
    * /var/lib/alircd/remotes
* user / group to switch to when running as root
    * user alircd
    * group alircd

How it works:

On the arduino a small sketch turns infrared impulses to decoded data. This
project uses a library that decodes many modern protocols but also supports
some older variants that use pulse distance. I did not yet implement pulse
width because I don't have a remote that does that.

On modern remotes, the Arduino will give a protocol, a numeric address and a
command. This can be then translated to a remote name and a button name.

On Pulse Distance remotes, we have a timing, a bit string length and the bit
string. The timing and bit string length is translated to a name for that
remote that is put in the "command" field - alphanumeric is possible.

PulseDistanceRemotes holds a has mapping a bit string length to an array of
timings (header start, gap mark and space for "1" and for "0"; finally the
name. Of the timing fits within 10 %, a remote pulse is assigned to that
entry and the name is used.

Then (for all remotes) the RemoteKeys hash holds data like
$RemoteKeys->{protocol_name}{command}{address_or_bitstring} = "key_string".
Also there is an entry $RemoteKeys->{protocol_name}{command}{"name"} =
"name_of_the_remote. Spaces don't work. Refer to the "remotes" directory for
example files.

If a key needs to be assigned to a different remote, one can write
["new_remote_name", "key_string"] instead of "key_string".

