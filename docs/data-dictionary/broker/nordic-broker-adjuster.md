# Nordic Broker Adjuster

Finance reconciles the nordic broker adjuster totals against the ledger at the end of each period.
Finance reconciles the nordic broker adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| broker ref | str | 10 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| container count | int | 5 |

Owner: Operations team.
