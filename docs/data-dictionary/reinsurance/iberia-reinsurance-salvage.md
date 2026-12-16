# Iberia Reinsurance Salvage

Finance reconciles the iberia reinsurance salvage totals against the ledger at the end of each period.
Every change to a iberia reinsurance salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| reinsurance ref | str | 10 |
| priority | int | 3 |
| vessel name | str | 40 |
| container count | int | 5 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |

Owner: Claims team.
