# Nordic Hull Document

The nordic hull document is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic hull document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| hull ref | str | 12 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| created ts | ts | 26 |

Owner: Finance team.
