# Levant Inland Peril

Finance reconciles the levant inland peril totals against the ledger at the end of each period.
The nightly batch picks up open levant inland peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| inland ref | str | 12 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| line count | int | 5 |
| cargo class | code | 4 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Finance team.
