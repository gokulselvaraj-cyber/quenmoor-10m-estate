# Iberia1Broker Salvage

Finance reconciles the iberia1broker salvage totals against the ledger at the end of each period.
Every change to a iberia1broker salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| broker ref | str | 12 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| vessel name | str | 40 |
| quantity | int | 9 |

Owner: Underwriting team.
