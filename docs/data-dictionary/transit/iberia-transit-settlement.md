# Iberia Transit Settlement

The nightly batch picks up open iberia transit settlement records and carries them into the bordereau extract.
The iberia transit settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| transit ref | str | 10 |
| created ts | ts | 26 |
| insured name | str | 60 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| updated ts | ts | 26 |

Owner: Operations team.
