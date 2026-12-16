# Baltic1Project Salvage

Finance reconciles the baltic1project salvage totals against the ledger at the end of each period.
Every change to a baltic1project salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| project ref | str | 12 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| port of loading | str | 5 |

Owner: Finance team.
