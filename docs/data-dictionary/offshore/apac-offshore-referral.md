# Apac Offshore Referral

The nightly batch picks up open apac offshore referral records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac offshore referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| offshore ref | str | 10 |
| insured name | str | 60 |
| broker ref | str | 14 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| priority | int | 3 |

Owner: Underwriting team.
