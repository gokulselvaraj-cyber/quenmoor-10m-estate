# Levant Storage Referral

The nightly batch picks up open levant storage referral records and carries them into the bordereau extract.
The nightly batch picks up open levant storage referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| storage ref | str | 10 |
| remarks | str | 120 |
| net amount | dec | 15 |
| country code | code | 2 |
| gross amount | dec | 15 |
| priority | int | 3 |
| status code | code | 3 |
| created ts | ts | 26 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |

Owner: Claims team.
