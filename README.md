# bierchermuesli.rspamd

Ansible role to install and configure [Rspamd](https://rspamd.com/) spam filtering system on Debian/Ubuntu hosts.

Installs from the official rspamd apt-stable repository, deploys local.d configuration, and optionally connects to Redis for Bayes training and greylisting.

## Requirements

- Debian / Ubuntu (tested on Bookworm)
- `become: true` at the play level (role tasks require root)
- Redis available (local or remote) for Bayes classifier and other stateful modules
- `wget` and `gpg` present on the target (standard on Debian, add to pre-tasks if minimal image)

## Role Variables

| Variable | Default | Description |
|---|---|---|
| `rspamd_pkgs` | `[rspamd]` | Packages to install |
| `rspamd_bind` | `localhost` | Worker controller bind address (`*` for any) |
| `rspamd_password` | `ChangeMe` | Controller web UI / API password — **always override** |
| `rspamd_redis` | `127.0.0.1` | Redis server address |
| `rspamd_redis_password` | `~` | Redis password (omitted if null) |
| `rspamd_debug` | `false` | Enable debug logging and debug_modules |
| `rspamd_local_addrs` | RFC-1918 + link-local | List of CIDR ranges treated as local/trusted |

### `rspamd_local_addrs` example

```yaml
rspamd_local_addrs:
  - 192.168.0.0/16
  - 10.0.0.0/8
  - 172.16.0.0/12
  - fd00::/8
  - 169.254.0.0/16
  - fe80::/10
```

## Dependencies

None. Redis must be provisioned separately (e.g. `geerlingguy.redis`).

## Example Playbook

```yaml
- hosts: mailservers
  become: true
  roles:
    - role: bierchermuesli.rspamd
      vars:
        rspamd_bind: "*"
        rspamd_password: "{{ vault_rspamd_password }}"
        rspamd_redis: 127.0.0.1
        rspamd_local_addrs:
          - 10.10.0.0/16
          - 192.168.1.0/24
```

## Tags

| Tag | Effect |
|---|---|
| `install` | Run package installation and repository setup only |
| `config` | Deploy/update configuration templates only |

## License

MIT

## Author

[bierchermuesli](https://github.com/bierchermuesli)
