# Levant2Liability Referral

Underwriting authority limits apply to the levant2liability referral; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2liability referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| liability ref | str | 12 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| effective date | date | 8 |

Owner: Operations team.
