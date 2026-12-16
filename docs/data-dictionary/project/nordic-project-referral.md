# Nordic Project Referral

Underwriting authority limits apply to the nordic project referral; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic project referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| project ref | str | 10 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| insured name | str | 60 |
| created ts | ts | 26 |

Owner: Operations team.
