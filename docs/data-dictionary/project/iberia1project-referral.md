# Iberia1Project Referral

The nightly batch picks up open iberia1project referral records and carries them into the bordereau extract.
The iberia1project referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| project ref | str | 16 |
| country code | code | 2 |
| priority | int | 3 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| created ts | ts | 26 |

Owner: Finance team.
