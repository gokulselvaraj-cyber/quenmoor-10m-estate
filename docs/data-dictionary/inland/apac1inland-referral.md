# Apac1Inland Referral

Underwriting authority limits apply to the apac1inland referral; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1inland referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| inland ref | str | 16 |
| created by | str | 12 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| peril code | code | 4 |
| contact email | str | 80 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| currency code | code | 3 |
| country code | code | 2 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| approved flag | bool | 1 |

Owner: Underwriting team.
