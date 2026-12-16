# Gulf Marine Tariff

The gulf marine tariff is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf marine tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| marine ref | str | 12 |
| vessel name | str | 40 |
| created by | str | 12 |
| insured name | str | 60 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |

Owner: Finance team.
