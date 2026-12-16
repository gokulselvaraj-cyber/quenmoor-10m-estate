# Emea Marine Port

Finance reconciles the emea marine port totals against the ledger at the end of each period.
Every change to a emea marine port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| marine ref | str | 10 |
| contact email | str | 80 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| updated ts | ts | 26 |

Owner: Underwriting team.
