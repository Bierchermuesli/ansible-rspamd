# {{ ansible_managed }}
# Included from top-level .conf file

type = "controller";
count = 1;
# secure_ip = "127.0.0.1";
# secure_ip = "::1";
# static_dir = "${WWWDIR}";

password = "{{ rspamd_password }}";
enable_password = "{{ rspamd_password }}";

bind_socket = "{{rspamd_bind}}:11334";