# Amer Project Insured

The amer project insured is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer project insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| project ref | str | 10 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| container count | int | 5 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
