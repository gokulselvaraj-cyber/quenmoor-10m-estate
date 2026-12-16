# Nordic Cargo Tariff

Finance reconciles the nordic cargo tariff totals against the ledger at the end of each period.
Every change to a nordic cargo tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| cargo ref | str | 10 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |

Owner: Finance team.
