# Amer1Liability Referral

The nightly batch picks up open amer1liability referral records and carries them into the bordereau extract.
The amer1liability referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| liability ref | str | 16 |
| peril code | code | 4 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| priority | int | 3 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| net amount | dec | 15 |

Owner: Operations team.
