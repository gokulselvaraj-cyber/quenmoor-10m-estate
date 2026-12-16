# Amer Storage Invoice

The amer storage invoice is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer storage invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| storage ref | str | 16 |
| peril code | code | 4 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| line count | int | 5 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| net amount | dec | 15 |

Owner: Operations team.
