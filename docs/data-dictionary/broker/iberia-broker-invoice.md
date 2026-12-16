# Iberia Broker Invoice

The iberia broker invoice is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia broker invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| broker ref | str | 10 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |

Owner: Finance team.
