# Levant Storage Payment

Finance reconciles the levant storage payment totals against the ledger at the end of each period.
The levant storage payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| storage ref | str | 12 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| priority | int | 3 |
| voyage ref | str | 16 |
| status code | code | 3 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| vessel name | str | 40 |

Owner: Finance team.
