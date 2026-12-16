# Apac Marine Tariff

The apac marine tariff is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac marine tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| marine ref | str | 16 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| country code | code | 2 |
| sum insured | dec | 15 |
| status code | code | 3 |

Owner: Finance team.
