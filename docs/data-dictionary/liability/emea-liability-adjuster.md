# Emea Liability Adjuster

Underwriting authority limits apply to the emea liability adjuster; amounts above the limit go to a referral queue.
The emea liability adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| liability ref | str | 10 |
| currency code | code | 3 |
| created by | str | 12 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| country code | code | 2 |
| voyage ref | str | 16 |
| priority | int | 3 |

Owner: Finance team.
