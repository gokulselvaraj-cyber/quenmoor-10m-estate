# Nordic Offshore Currency

The nordic offshore currency is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic offshore currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| offshore ref | str | 16 |
| insured name | str | 60 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| status code | code | 3 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| peril code | code | 4 |

Owner: Finance team.
