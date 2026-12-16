# Levant2Transit Referral

Underwriting authority limits apply to the levant2transit referral; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2transit referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| transit ref | str | 12 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| insured name | str | 60 |
| line count | int | 5 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| status code | code | 3 |

Owner: Underwriting team.
