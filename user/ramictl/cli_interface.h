#ifndef CLI_INTERFACE_H
#define CLI_INTERFACE_H

// Displays help text for available CLI commands
void rami_cli_show_help();

// Dispatches a CLI command to its handler
int rami_cli_dispatch(const char *cmd, int argc, char *argv[]);

#endif // CLI_INTERFACE_H

