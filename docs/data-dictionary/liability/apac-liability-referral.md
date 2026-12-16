# Apac Liability Referral

The nightly batch picks up open apac liability referral records and carries them into the bordereau extract.
The nightly batch picks up open apac liability referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| liability ref | str | 10 |
| country code | code | 2 |
| currency code | code | 3 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| effective date | date | 8 |

Owner: Claims team.
