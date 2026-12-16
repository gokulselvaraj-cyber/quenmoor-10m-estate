# Apac1Offshore Payment

The apac1offshore payment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1offshore payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| offshore ref | str | 16 |
| currency code | code | 3 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| created by | str | 12 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| line count | int | 5 |

Owner: Underwriting team.
