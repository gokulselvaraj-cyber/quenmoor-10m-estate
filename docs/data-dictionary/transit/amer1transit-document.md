# Amer1Transit Document

Finance reconciles the amer1transit document totals against the ledger at the end of each period.
The amer1transit document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| transit ref | str | 16 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| currency code | code | 3 |
| country code | code | 2 |
| tax amount | dec | 13 |
| priority | int | 3 |
| gross weight kg | dec | 11 |

Owner: Finance team.
