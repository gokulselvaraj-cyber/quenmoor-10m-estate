# Emea1Reinsurance Container

The emea1reinsurance container is created when the broker binds cover and is closed once the final settlement is posted.
The emea1reinsurance container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| reinsurance ref | str | 12 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |

Owner: Finance team.
