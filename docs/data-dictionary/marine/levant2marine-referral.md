# Levant2Marine Referral

The nightly batch picks up open levant2marine referral records and carries them into the bordereau extract.
The levant2marine referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| marine ref | str | 10 |
| broker ref | str | 14 |
| created by | str | 12 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| container count | int | 5 |

Owner: Claims team.
