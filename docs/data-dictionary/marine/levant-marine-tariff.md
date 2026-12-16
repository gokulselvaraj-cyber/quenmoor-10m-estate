# Levant Marine Tariff

Finance reconciles the levant marine tariff totals against the ledger at the end of each period.
The levant marine tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| marine ref | str | 16 |
| contact email | str | 80 |
| created by | str | 12 |
| container count | int | 5 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| insured name | str | 60 |

Owner: Finance team.
