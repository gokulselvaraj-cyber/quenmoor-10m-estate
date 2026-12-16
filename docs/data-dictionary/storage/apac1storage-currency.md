# Apac1Storage Currency

The apac1storage currency is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1storage currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| storage ref | str | 12 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| net amount | dec | 15 |

Owner: Finance team.
