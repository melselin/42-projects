*This project has been created as part of the 42 curriculum by mwelfrin.*

## 🐋 INCEPTION 🐳

## ⋆˚꩜｡🌊📖 Description 📖⋆˚꩜｡🫧
Inception is a system administration project that aims to broaden knowledge of Docker and containerization.
 The project involves setting up a small infrastructure composed of multiple services, each running in its own Docker container.

## 📋 Instructions

### Prerequisites
- Linux-based OS (Debian/Ubuntu recommended)
- Docker installed
- Docker Compose installed
- Make installed

### Installation & Execution

1. **Clone the repository:**

git clone git@vogsphere.42luxembourg.lu:vogsphere/intra-uuid-632d3c93-d9e7-4105-8b2f-c3b1e1118546-7020452-mwelfrin inception

2. **Go inside the repository:**

cd inception

3. **Set up .env:**

Retrive .env and paste it to the secrets folder

4. **Ready to go:**

make

## 📚 Resources
### Documentation
- [Docker Documentation](https://docs.docker.com/)
- [NGINX Documentation](https://nginx.org/en/docs/)
- [WordPress Documentation](https://wordpress.org/documentation/)
- [MariaDB Documentation](https://mariadb.com/kb/en/documentation/)

### AI Usage°‧ 𓆝 𓆟 𓆞 ·｡°‧🫧⋆.ೃ࿔*:･

During this project, AI was used for:

| Task | How AI helped |
| :--- | :--- |
| **Project planning** | Understanding requirements and best practices |
| **Debugging** | Errors, database connection issues, volume mount problems |

## 🛠️ Technical Choices & Comparisons 

### Virtual Machines vs Docker

| Aspect | Virtual Machine | Docker Container |
| :--- | :--- | :--- |
| **Resource usage** | Heavy (full OS) | Lightweight (shares host kernel) |
| **Startup time** | Minutes | Seconds |
| **Isolation** | Complete hardware virtualization | Process-level isolation |
| **Portability** | Less portable (VM images are large) | Highly portable (images are small) |
| **Use case** | When full OS isolation is needed | For microservices and development |

### Secrets vs Environment Variables

| Aspect | Secrets | Environment Variables |
| :--- | :--- | :--- |
| **Security** | Encrypted, not exposed in logs | Can appear in logs and debug info |
| **Access** | Only accessible by the service | Accessible by any child process |
| **Storage** | Managed by orchestration tools | Stored in .env files (excluded from Git) |
| **Rotation** | Easier to rotate | Requires container restart |
| **Use case** | Production sensitive data | Development and non-sensitive config |

### Docker Network vs Host Network

| Aspect | Docker Network | Host Network |
| :--- | :--- | :--- |
| **Isolation** | Network isolated from host | Shares host's network stack |
| **Port conflicts** | No conflicts (containers have internal IPs) | Risk of port conflicts with host |
| **Performance** | Slight overhead | Direct access, no overhead |
| **Security** | Better (containers don't see host network) | Less secure (container can bind to any port) |
| **Use case** | Default, recommended approach | When performance is critical |

### Docker Volumes vs Bind Mounts

| Aspect | Docker Volumes | Bind Mounts |
| :--- | :--- | :--- |
| **Management** | Managed by Docker | Managed by user |
| **Backup** | Easy (docker volume inspect) | Manual backup required |
| **Permissions** | Handled by Docker | Depends on host permissions |
| **Portability** | Highly portable | Less portable (uses absolute paths) |
| **Use case** | Persistent data in production | Development (live code updates) |


## 𓆝 𓆟 𓆞 𓆝𓆝 𓆟 𓆞 𓆝𓆝 𓆟 𓆞 𓆝𓆝 𓆟 𓆞 𓆝𓆝 𓆟 𓆞 𓆝𓆝 𓆟 𓆞 𓆝𓆝 𓆟

⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣤⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣀⣀⣀⠀⠀⠀⠀⠀⠀⢹⣛⣷⣶⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⢀⣠⠴⣒⡮⠭⠉⠉⢐⠊⢋⡉⠉⠉⢒⣒⠬⢄⡉⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⢀⡴⣫⠤⠖⠒⠈⠉⠉⠀⠀⠀⠀⠈⠒⠂⠀⣠⠉⣑⠚⠵⣦⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⡰⡻⠋⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠉⠘⠳⠀⠒⠙⢦⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢴⣼⣿⡄⠀⠀
⠀⠀⣰⠟⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠙⢦⠀⠀⠀⠀⠀⠀⠀⣤⣄⠀⠀⠁⠉⠀⠀⠀
⠀⢠⠏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠳⡀⠀⠀⠀⠀⢰⢷⣿⣷⡄⠀⢀⣀⣀⣀
⠀⣸⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠙⣄⠀⠀⠀⢸⣻⠚⠙⣧⢾⢿⣯⣿⡿
⠀⡏⠀⢀⡀⠀⣀⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣀⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠣⡀⠀⠀⠳⢤⡽⢏⠋⠀⠈⣽⠇
⢀⣇⣀⣈⣓⣋⣁⣀⣙⣒⣚⡁⠀⠀⢀⣀⣀⠀⠀⢿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⣓⢦⣤⣾⣧⡟⠦⠶⠞⠋⠀
⠈⡏⠇⠀⡇⠀⡇⠀⡇⠀⡇⠉⡏⠉⡟⠛⡫⠤⣀⣀⣉⡀⠀⠀⠀⢀⣴⣦⣄⠀⠀⠀⠀⠀⠀⠀⠀⠈⠀⢹⣿⡿⠀⠀⠀⠀⠀⠀
⠀⣇⢸⠀⡇⠀⡇⠀⡇⠀⡁⠀⡇⠀⡇⠀⡇⠀⢸⢹⠀⡧⡀⠀⠀⢸⣿⣿⣿⣷⣄⡀⠀⠀⠀⠀⠀⠀⣶⣾⡟⠁⠀⠀⠀⠀⠀⠀
⠀⠘⢾⣆⢸⠀⢣⠀⡇⠀⡇⠀⡇⠀⡇⠀⢱⠀⢸⠈⠚⡇⡌⢦⡀⠈⢿⣿⣿⣿⣿⣿⣦⡀⠀⢠⣶⣾⣿⠋⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠈⠙⣦⣣⡘⣆⠸⡀⢳⡀⢱⠀⢱⠀⠸⡀⠘⡄⠀⣷⠗⢰⠈⠓⡾⢿⣿⣿⣿⣿⣿⣿⣦⣤⡿⠋⢁⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠹⠛⠛⠛⠓⠿⠦⠷⠦⢷⣤⣷⣄⣳⣄⣱⣄⣘⣦⣀⣳⣤⡽⠦⠴⠾⠟⠛⣿⢿⣿⠿⠿⠿⠿⠄⠀⠀⠀⠀⠀⠀⠀⠀




## 𓆝 𓆟 𓆞 𓆝𓆝 𓆟 𓆞 𓆝𓆝 𓆟 𓆞 𓆝𓆝 𓆟 𓆞 𓆝𓆝 𓆟 𓆞 𓆝𓆝 𓆟 𓆞 𓆝𓆝 𓆟



### Services included: 
- **NGINX** - Web server with TLSv1.2/TLSv1.3 only
- **WordPress + PHP-FPM** - Content management system
- **MariaDB** - Database server
- **Static Website** (Bonus) - Simple HTML page served on port 8080

### Features:
- Docker Compose orchestration
- Persistent storage with Docker named volumes
- Custom Dockerfiles (no pre-built images from DockerHub except base OS)
- Environment variables for sensitive data
- Automatic container restart on crash
- NGINX as the only entry point (port 443)


## Project Structure

<pre style="font-family: monospace; line-height: 1.2;">
<code>
inception/
├── Makefile
├── README.md
├── USER_DOC.md
├── DEV_DOC.md
└── srcs/
    ├── docker-compose.yml
    ├── .env
    └── requirements/
        ├── nginx/
        │   ├── Dockerfile
        │   └── conf/
        │       └── nginx.conf
        ├── wordpress/
        │   ├── Dockerfile
        │   ├── conf/
        │   │   └── www.conf
        │   └── tools/
        │       └── entrypoint.sh
        ├── mariadb/
        │   ├── Dockerfile
        │   ├── conf/
        │   │   └── 50-server.cnf
        │   └── tools/
        │       └── entrypoint.sh
        └── bonus/
            └── static_website/
                ├── Dockerfile
                ├── conf/
                │   └── static.conf
                └── index.html

⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜
⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜
⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜
⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜
⬜⬜⬜⬜💧⬜💧⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜
⬜⬜⬜💧⬜💧⬜💧⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜⬜
⬜⬜⬜⬜⬜💧⬜⬜⬜⬜⬜⬜⬜⬜⬛⬜⬛⬜⬜⬜
⬜⬜⬜⬜⬜💧⬜⬜⬜⬜⬜⬜⬜⬛🟦⬛🟦⬛⬜⬜
⬜⬜⬜⬜⬜💧⬜⬜⬜⬜⬜⬜⬜⬛🟦🟦🟦⬛⬜⬜
⬜⬛⬛⬛⬛⬛⬛⬛⬛⬛⬜⬜⬜⬜⬛🟦⬛⬜⬜⬜
⬜⬛🟦🟦🟦🟦🟦🟦🟦🟦⬛⬜⬜⬜⬛🟦⬛⬜⬜⬜
⬜⬛⬜⬜⬜⬜🟦⬛🟦🟦🟦⬛⬛⬛🟦🟦⬛⬜⬜⬜
🌊🌊⬛⬜⬜⬜🟦🟦🟦🟦🟦🟦🟦🟦🟦🟦⬛🌊🌊🌊
🌊🌊🌊⬛⬜⬜🟦🟦🟦🟦🟦🟦🟦🟦⬜⬛🌊🌊🌊🌊
🌊🌊🌊🌊⬛⬜🟦⬛🟦⬛🟦🟦⬜⬜⬜⬛🌊🌊🌊🌊
🌊🌊🌊🌊⬛⬛⬜⬛🟦⬛⬜⬜⬛⬛⬛🌊🌊🌊🌊🌊
🌊🌊🌊🌊⬛🟦⬛⬛🟦⬛⬛⬛🌊🌊🌊🌊🌊🌊🌊🌊
🌊🌊🌊🌊🌊⬛🌊⬛🟦⬛🌊🌊🌊🌊🌊🌊🌊🌊🌊🌊
🌊🌊🌊🌊🌊🌊🌊🌊⬛🌊🌊🌊🌊🌊🌊🌊🌊🌊🌊🌊
🌊🌊🌊🌊🌊🌊🌊🌊🌊🌊🌊🌊🌊🌊🌊🌊🌊🌊🌊🌊
</code>
</pre>

## 🎯 Project Status

✅ **Mandatory part completed**
   - NGINX with TLSv1.2/TLSv1.3
   - WordPress + PHP-FPM
   - MariaDB
   - Docker volumes and network
   - Makefile and .env configuration

✅ **Bonus part (partial)**
   - Static website on port 8080

## 📝 License

This project is part of the 42 curriculum and is intended for educational purposes.
## 𓆝 𓆟 𓆞 𓆝𓆝 𓆟 𓆞 𓆝𓆝 𓆟 𓆞 𓆝𓆝 𓆟 𓆞 𓆝𓆝 𓆟 𓆞 𓆝𓆝 𓆟 𓆞 𓆝𓆝 𓆟
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢻⣦⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢿⣿⣆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣾⣿⣿⡆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣠⠤⢒⡊⠉⠍⠍⡙⠋⠭⠍⣉⠒⠶⠒⠤⢄⣀⠀⠀⢰⣿⡿⣿⣰⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣔⣪⣭⣗⣲⣓⢒⡭⢩⢒⠲⢤⠊⡁⠒⠭⠔⣂⠬⢐⠢⠉⠓⠼⣽⣿⡿⣿⣣⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⢞⣵⣿⣷⢶⣾⣶⣷⣿⣤⣌⣩⢘⠂⢌⡌⢝⡒⠤⣀⠉⠒⠍⠓⠤⣀⠈⠙⣿⣿⢿⣧⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⢎⣾⣿⣿⣿⣾⣿⣿⣻⣿⣿⣿⣿⣮⣴⡈⠡⠬⠑⠶⢍⡒⠤⣀⠀⠀⠉⠒⢄⡉⠛⢾⣿⡆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣮⣿⣿⣿⣳⣿⣿⣻⣿⣻⣿⣿⣿⣿⣾⣿⢿⣿⣶⣮⣤⢒⢬⣑⠬⡑⢤⡀⠀⠦⣈⠒⠄⡙⠽⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⣟⣿⣿⣿⣿⣿⣽⣿⣽⡛⣿⣷⣾⣿⣏⢿⡽⣣⡗⣾⣳⡑⢮⡑⢬⣣⣍⡃⢄⡀⠉⠲⢌⡀⢘⠢⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⣿⣿⣯⣿⠟⠙⠛⠛⠩⢏⡻⣿⣟⣿⣿⣿⣾⢿⣟⣽⡖⣛⣽⣦⡙⢆⠸⣶⡒⢤⣍⠂⠀⠀⢉⠢⣌⠀⠑⠤⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⣿⣿⠟⠁⠀⠀⠀⠀⠀⠀⠈⠑⢿⣿⣯⣿⠿⣿⣿⣿⣯⣿⣾⣿⣿⣾⣵⢦⡉⠃⠉⠳⣦⣄⠀⠥⡀⠁⠀⠑⠪⡑⠤⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⣿⣧⣴⣠⢄⠀⠀⠀⠀⠀⠀⠀⠀⠈⢙⣿⣟⡿⣿⣷⣭⣭⣛⣭⣿⣿⣾⣖⠙⠳⢬⡁⠰⣤⡉⠢⢌⡑⠢⣈⠀⠢⢍⠢⢕⡢⢄⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⣾⣿⣿⣿⣿⢿⢷⣷⣄⠀⠀⠀⠀⠀⠀⠀⠀⠙⢟⢿⣿⣻⣿⣿⣯⣽⣷⣿⣿⣿⣿⣄⠂⡉⠢⣄⠙⠲⣄⣉⠲⣌⡙⠢⣄⡈⠑⢈⠀⠉⠢⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡼⣿⣿⣻⣿⣿⣭⡿⣻⣿⣿⣵⡀⠀⠀⠀⠀⠀⠀⠀⠀⠱⡙⣿⣿⣟⣿⣿⣿⣟⣻⣿⣿⣿⣷⣄⣀⠄⡑⠆⣌⠓⠷⡤⢬⠳⣄⡀⠲⠤⣙⠓⠢⣈⢣⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢳⣻⡿⣽⣿⡉⠻⢿⣿⣿⣞⣿⣿⣦⣀⠀⠀⠀⠀⠀⠀⠀⠈⠪⡻⣿⣛⣿⣷⣿⣷⣯⣟⣿⢻⣿⢿⣷⣾⣶⣬⣗⠦⠑⢭⡓⢮⣛⣷⣮⣕⣙⠢⣄⣛⣿⡄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡿⣿⣿⡏⠀⠀⠀⠀⠉⠉⠙⠉⠉⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠚⢍⠻⠿⣾⣿⣯⣟⣽⣿⣿⣿⣯⣿⣿⢿⣻⣷⡭⢀⠞⠷⣜⣿⣷⣮⣽⣿⣴⣻⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢇⢿⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠒⠬⣙⡻⣿⣻⣿⣟⣿⣾⣿⡿⣿⣿⣿⣿⣷⣬⣷⣿⣿⣿⣿⣿⣿⣿⣿⡿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠪⢻⠷⢦⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠁⠚⠙⠻⢿⣿⠿⣿⣿⣿⣿⣿⣾⣿⣿⣿⣿⣿⣿⣿⡿⠿⠛⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠉⠉⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠉⠉⠉⠀⠉⠉⠛⠛⠛⠋⠉⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⣠⣤⣦⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⠴⣪⣶⣿⣽⡟⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣾⣿⣺⣿⢿⡞⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢰⣿⣿⣽⣻⣿⡝⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⣀⡠⠤⠀⡐⡒⢖⣶⢶⡲⣖⡶⣶⣤⣄⣀⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣷⣿⣯⢿⢿⣯⣤⣄⣀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⡴⠉⠠⣌⣣⣷⣶⣹⣞⣵⣏⣷⣿⣾⣷⣯⣟⣻⡝⣻⡖⣦⣤⣀⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⡠⣤⣤⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⣤⣾⣿⣟⣻⢿⣿⡻⣿⣿⣷⢷⣦⣄⡀⠀⠀⠀⠀
⠀⠀⢰⠙⠒⠬⣿⣻⣿⣾⡿⣾⣿⣟⣿⣿⣟⣿⣿⣿⣷⢿⣦⡝⣞⣶⢯⣟⡷⢮⣶⣶⣤⣤⣤⢴⣶⣶⣾⣿⣷⣶⣿⢿⠃⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⣤⣶⣿⢿⣻⢽⡲⣟⣵⣿⣽⣿⣿⣿⣿⡿⣿⣿⣿⣷⣶⣆⠀
⠀⠀⠘⡄⠢⣄⠊⠑⠯⣛⣿⣟⣿⢿⣿⣻⣿⣿⣭⣿⣿⣿⣻⣿⠿⣿⣯⣻⣿⣿⣼⣮⢿⣽⣯⣿⣷⣿⣽⢾⣞⡷⣿⣥⣤⣠⣤⣤⣤⣠⣴⣲⣭⣿⣿⢿⣻⡯⣿⣯⡿⣫⠞⠁⠀⠀⠈⠉⠉⠛⠛⠛⠛⠉⠉⠉⠁⠀⠀
⠀⠀⠀⠈⢆⠀⠙⢄⡑⠬⡑⠻⣾⢿⣷⣿⡻⢿⣷⣿⣿⣟⣿⣿⣿⣿⢿⣿⣿⣿⣿⣟⣿⣿⣻⣿⣿⣿⢯⣽⡾⣿⣻⣯⣟⣽⣯⣽⣿⣿⣿⣿⢿⣿⣿⣯⣿⣯⣵⠏⠊⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠳⣄⠀⠩⢀⠪⣑⠬⡙⠿⢿⣿⣿⣿⣿⣷⡛⣿⣿⣿⣿⣿⣿⣻⣯⣿⣿⣯⢽⣿⣿⡽⣿⣾⣿⣿⣿⣿⣿⣿⣾⣽⣿⣿⣿⣿⣿⣿⣾⣷⣿⡿⠋⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠈⠣⡢⣀⠈⠢⣑⠆⢱⠢⣌⣿⣿⣿⣮⣿⣻⢿⣻⣿⣽⣿⣿⣿⣿⡿⣿⡿⣿⣿⣿⣿⣯⣿⣯⣿⣭⣿⣩⣿⣿⣿⣿⢿⣿⣿⣧⡿⡟⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠈⠫⣢⠐⠠⣙⠦⣑⢤⡉⢿⣿⣿⣿⡻⡽⣿⣷⣿⣿⣿⣿⣿⣿⣻⣿⣯⣿⣿⣟⣿⣿⢻⣿⣷⡞⡿⣿⣷⣿⣿⣿⣿⠿⠟⠋⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠑⢥⣠⡙⠪⢗⣽⣻⢿⣿⡯⡿⣿⠒⠊⠩⠍⠙⠛⠛⠛⠻⠿⠿⠿⣿⣿⣿⣿⣿⠻⠯⠿⠛⠛⢛⣃⠭⠋⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠛⣧⣆⢈⣛⠿⣾⣿⣷⡧⣛⡦⡤⣄⣀⣐⢂⠠⠔⢂⠒⠒⢂⣉⣉⣉⣉⣉⣄⣠⢤⡶⠔⠊⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⣿⣽⣿⣶⡽⡿⣿⣿⣿⣿⢿⣮⡢⡤⠤⠤⠥⠥⠬⠬⠭⢩⣔⣒⠶⠦⠔⠒⠉⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢛⢿⣽⣿⣇⠈⠻⣿⢿⡿⣿⢿⡜⡗⠞⠓⠒⠓⠋⠉⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠙⣻⣿⡿⠀⠀⠈⢿⣽⣽⣟⣿⣇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢻⡇⠀⠀⠀⠀⠙⢿⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠁⠀⠀⠀⠀⠀⠀⠙⠿⣿⣇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀



## 𓆝 𓆟 𓆞 𓆝𓆝 𓆟 𓆞 𓆝𓆝 𓆟 𓆞 𓆝𓆝 𓆟 𓆞 𓆝𓆝 𓆟 𓆞 𓆝𓆝 𓆟 𓆞 𓆝𓆝 𓆟

⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
