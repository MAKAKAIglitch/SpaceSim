# Security Policy

## Supported versions

SpaceSim is currently in the concept / pre-alpha stage. There are no stable releases yet. Security fixes will be applied to the active development version.

## Reporting a vulnerability

Please do not publish exploitable vulnerability details in a public issue or pull request.

If GitHub's private vulnerability reporting is enabled for this repository, use the **Report a vulnerability** option in the repository's Security tab.

If private vulnerability reporting is not available, contact the repository maintainers privately through GitHub and ask for a secure reporting route. Do not include exploit details in a public issue.

When reporting, include:

- A concise description of the affected component.
- The impact and conditions required to reproduce the issue.
- A minimal proof of concept, if safe to share privately.
- A suggested mitigation, if you have one.

Please allow maintainers reasonable time to investigate and prepare a fix before public disclosure.

## Scope

Security reports are especially relevant to:

- Network protocol parsing and server authority.
- Dedicated server authentication and permissions.
- Lua sandboxing and mod isolation.
- Save-file and asset parsing.
- Dependency vulnerabilities.
- Privilege boundaries and filesystem access.

## Secrets and private data

Never commit passwords, tokens, private keys, personal information, private server addresses, or machine-specific paths. If a secret is exposed, revoke or rotate it immediately; deleting it from the latest commit does not make it safe again.
