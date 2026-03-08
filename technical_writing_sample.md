# The TLS Handshake is one of the most important conversations happening on the internet

The TLS Handshake is one of the most important conversations happening on the internet because it's how two computers agree to communicate securely. When you visit a website, your device and the server start this handshake to set up encryption. This process makes sure no one else can spy on or change the information between you and the site. Without the TLS Handshake, sensitive data like passwords or credit card numbers could be exposed. So, though it's a brief exchange, it's what keeps your online connection safe and private.

You might not realize it, but each time you open a banking app, pull up a login page, or hit "Submit" on a form, your device and a server somewhere are quickly exchanging a neat little set of messages before any of your actual information gets sent. That chat is the TLS handshake. It's that moment when two strangers online come up with a secret way to talk that only they understand—and they do it so cleverly that no one listening in can figure it out. No handshake, no padlock. If there's no padlock, you can't trust it. Knowing how it works isn't just something to study; it's the foundation for pretty much everything we do online.

## What problem does it solve?

The internet runs on TCP, where you send packets and the other side receives them. The catch is that everyone else along the way—your ISP, the coffee-shop router, a government, or even an attacker—can see those packets as well. Typing a password or sending a credit card number over plain TCP is like writing it on a postcard for anyone to read. TLS solves this by making the channel a private, secure pipe that confirms the identity on both ends. But before anything else, the client and server need to agree on how they'll handle encryption, and they have to figure that out over the same public channel. That's what the handshake is meant for.

When two devices do a handshake, they basically agree on how to talk to each other. They exchange information about things like the type of connection, speed, or security settings. It's like a quick conversation where they say, "Hey, can we work together?" and the other replies, "Yeah, here's what I can do," so they both know what to expect. This way, they set up the rules before they start sending data back and forth.

The handshake is a simple process that happens on top of TCP. It basically goes like this.

### Hello to both sides

The client starts by sending a "ClientHello" message, which includes the TLS versions it supports, a list of cipher suites (these are combinations of key exchange, encryption, and integrity methods), and a random value. The server responds with "ServerHello," which includes the version it picked, the cipher suite it selected, and its own random value. So far, there's nothing hidden; they're just sharing what they're able to do and what they plan to use.

I'm just someone here to help with whatever you need.

The server sends its certificate, which is basically a signed note saying "this public key belongs to this name." The client, or the library it relies on such as OpenSSL or wolfSSL, verifies the signature using a list of trusted roots. If the math adds up and the name matches the host you're connecting to, you can be fairly sure you're actually talking to the right server and not someone pretending to be it. This is the part where "secure" really matters: if it wasn't there, someone in the middle could just do the handshake with you and the server separately, passing messages along without you realizing it.

### Secrets

Both the server and the client use the server's public key—and sometimes the client's too, depending on the cipher suite—to create matching session keys. The specifics change depending on the suite, like Diffie–Hellman or ECDHE. The point is still the same: only those two parties have the keys in the end. The random values from the hellos get mixed in to make sure each connection ends up with its own set of keys, even if you connect to the same server again.

### Done

They send each other "Finished" messages that are both encrypted and checked for integrity using the new keys. If those check out, the handshake is complete. After that point, all application data like HTTP or email is encrypted and authenticated using those session keys. Anyone listening in on the wire just hears nonsense.

## Why you see it everywhere

TLS was mostly used for "sensitive" pages before, like login and payment pages. Today, it's just how things are. Browsers show non-HTTPS sites as unsafe, and APIs and mobile apps expect TLS to be in place. The handshake provides three key things all at once: confidentiality, so no one listening in can read the data; integrity, meaning you'll know if anything has been tampered with; and authentication, which lets you be sure who you're communicating with, at least on the server side. After libraries and hardware made it cheap and fast, there was no real reason to send traffic in the clear. So now, the handshake isn't something unusual; it's just how things normally go. Billions of connections happen every day because of it.

## Why it matters to you as a programmer

If you're working with C and need to send data over the network, you'll end up dealing with this layer at some point. If you're working with OpenSSL, wolfSSL, or any other library, the basic process stays the same: you start by creating a context, then attach a socket, run the handshake, and finally read and write through an encrypted pipe. Knowing what the handshake does and why checking certificates and picking the right cipher is important lets you set it up properly and steer clear of mistakes that can cause downgrade attacks or fake certificates. Sometimes, a bit of theory helps you understand the code better, and then seeing the code in action makes the theory clearer.

So next time you spot the padlock or type https://, remember you're doing more than just "using encryption." You're depending on a quick, clear interaction behind the scenes—the handshake—to keep everything else on the internet working smoothly. That's why I think it's one of the most important and interesting examples of real-world protocol design.
