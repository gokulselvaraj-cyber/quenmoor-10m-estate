# Emea1Reinsurance Renewal

The emea1reinsurance renewal is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1reinsurance renewal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| reinsurance ref | str | 10 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| country code | code | 2 |
| priority | int | 3 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| status code | code | 3 |
| insured name | str | 60 |
| updated ts | ts | 26 |

Owner: Underwriting team.
