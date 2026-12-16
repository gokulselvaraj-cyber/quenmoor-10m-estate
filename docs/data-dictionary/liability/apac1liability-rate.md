# Apac1Liability Rate

Finance reconciles the apac1liability rate totals against the ledger at the end of each period.
The apac1liability rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| liability ref | str | 10 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| country code | code | 2 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |

Owner: Claims team.
