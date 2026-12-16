# Amer1Inland Hold

Finance reconciles the amer1inland hold totals against the ledger at the end of each period.
Every change to a amer1inland hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| inland ref | str | 12 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| line count | int | 5 |
| quantity | int | 9 |
| container count | int | 5 |

Owner: Operations team.
