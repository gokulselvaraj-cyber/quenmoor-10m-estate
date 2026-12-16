# Emea1Reinsurance Accumulation

The nightly batch picks up open emea1reinsurance accumulation records and carries them into the bordereau extract.
The emea1reinsurance accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| reinsurance ref | str | 12 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
