# Iberia1Inland Referral

The nightly batch picks up open iberia1inland referral records and carries them into the bordereau extract.
The iberia1inland referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| inland ref | str | 12 |
| broker ref | str | 14 |
| container count | int | 5 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |

Owner: Claims team.
