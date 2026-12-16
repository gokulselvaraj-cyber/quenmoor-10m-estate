# Amer Broker Route

Finance reconciles the amer broker route totals against the ledger at the end of each period.
Every change to a amer broker route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| broker ref | str | 16 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| quantity | int | 9 |

Owner: Claims team.
