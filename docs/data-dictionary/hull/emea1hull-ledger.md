# Emea1Hull Ledger

Every change to a emea1hull ledger is written to the audit table with the user id and a timestamp.
Every change to a emea1hull ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| hull ref | str | 10 |
| settlement date | date | 8 |
| line count | int | 5 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| contact email | str | 80 |

Owner: Claims team.
