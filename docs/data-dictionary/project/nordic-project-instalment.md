# Nordic Project Instalment

The nightly batch picks up open nordic project instalment records and carries them into the bordereau extract.
The nordic project instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| project ref | str | 10 |
| country code | code | 2 |
| currency code | code | 3 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| created by | str | 12 |
| gross amount | dec | 15 |
| line count | int | 5 |

Owner: Underwriting team.
