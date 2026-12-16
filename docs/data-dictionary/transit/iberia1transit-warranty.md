# Iberia1Transit Warranty

The iberia1transit warranty is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1transit warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| transit ref | str | 10 |
| vessel name | str | 40 |
| insured name | str | 60 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| tax amount | dec | 13 |

Owner: Finance team.
