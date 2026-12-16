# Gulf1Reinsurance Bordereau

The gulf1reinsurance bordereau is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1reinsurance bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| reinsurance ref | str | 16 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |

Owner: Underwriting team.
