# Amer Project Referral

The amer project referral is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer project referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| project ref | str | 10 |
| insured name | str | 60 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| quantity | int | 9 |
| contact email | str | 80 |

Owner: Operations team.
