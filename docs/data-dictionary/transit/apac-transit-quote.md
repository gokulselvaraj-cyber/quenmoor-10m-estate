# Apac Transit Quote

The apac transit quote is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac transit quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| transit ref | str | 12 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| priority | int | 3 |
| insured name | str | 60 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| container count | int | 5 |

Owner: Underwriting team.
