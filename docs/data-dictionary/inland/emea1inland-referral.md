# Emea1Inland Referral

The nightly batch picks up open emea1inland referral records and carries them into the bordereau extract.
The emea1inland referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| inland ref | str | 12 |
| priority | int | 3 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| line count | int | 5 |
| country code | code | 2 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Finance team.
