# Nordic Storage Rate

Finance reconciles the nordic storage rate totals against the ledger at the end of each period.
The nordic storage rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| storage ref | str | 12 |
| remarks | str | 120 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |

Owner: Claims team.
