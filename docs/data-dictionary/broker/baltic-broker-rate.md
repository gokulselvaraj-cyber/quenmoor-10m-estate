# Baltic Broker Rate

Finance reconciles the baltic broker rate totals against the ledger at the end of each period.
Every change to a baltic broker rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| broker ref | str | 12 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| created by | str | 12 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| country code | code | 2 |

Owner: Operations team.
