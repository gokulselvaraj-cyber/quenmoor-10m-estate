# Apac Hull Peril

The nightly batch picks up open apac hull peril records and carries them into the bordereau extract.
The apac hull peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| hull ref | str | 12 |
| status code | code | 3 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| line count | int | 5 |

Owner: Claims team.
