# Baltic1Reinsurance Bordereau

The nightly batch picks up open baltic1reinsurance bordereau records and carries them into the bordereau extract.
The baltic1reinsurance bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| reinsurance ref | str | 16 |
| approved flag | bool | 1 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| settlement date | date | 8 |
| insured name | str | 60 |

Owner: Operations team.
