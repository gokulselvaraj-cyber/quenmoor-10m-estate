# Emea1Fleet Hold

Finance reconciles the emea1fleet hold totals against the ledger at the end of each period.
Every change to a emea1fleet hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| fleet ref | str | 16 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| status code | code | 3 |

Owner: Operations team.
