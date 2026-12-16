# Amer Storage Tariff

Finance reconciles the amer storage tariff totals against the ledger at the end of each period.
Every change to a amer storage tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| storage ref | str | 16 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Operations team.
