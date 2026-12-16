# Apac Storage Currency

Finance reconciles the apac storage currency totals against the ledger at the end of each period.
The apac storage currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| storage ref | str | 12 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| insured name | str | 60 |

Owner: Reinsurance team.
