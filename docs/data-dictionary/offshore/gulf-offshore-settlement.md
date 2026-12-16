# Gulf Offshore Settlement

The gulf offshore settlement is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf offshore settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| offshore ref | str | 16 |
| country code | code | 2 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| contact email | str | 80 |
| gross amount | dec | 15 |

Owner: Finance team.
