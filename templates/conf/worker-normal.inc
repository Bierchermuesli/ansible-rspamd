# {{ ansible_managed }}
# Included from top-level .conf file

type = "normal";
mime = true;
task_timeout = 8s;

# bind_socket = "/run/rspamd/worker.sock mode=0660 owner=_rspamd";

bind_socket = "{{rspamd_bind}}:11333";

enabled = false;