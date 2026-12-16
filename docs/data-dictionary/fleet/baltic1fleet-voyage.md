# Baltic1Fleet Voyage

Every change to a baltic1fleet voyage is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1fleet voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| fleet ref | str | 16 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |

Owner: Finance team.
