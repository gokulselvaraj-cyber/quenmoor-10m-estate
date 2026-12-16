# Baltic1Transit Referral

Underwriting authority limits apply to the baltic1transit referral; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1transit referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| transit ref | str | 10 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| status code | code | 3 |
| effective date | date | 8 |

Owner: Finance team.
