# Nordic1Fleet Referral

The nordic1fleet referral is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1fleet referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| fleet ref | str | 16 |
| tax amount | dec | 13 |
| line count | int | 5 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| container count | int | 5 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| currency code | code | 3 |

Owner: Reinsurance team.
