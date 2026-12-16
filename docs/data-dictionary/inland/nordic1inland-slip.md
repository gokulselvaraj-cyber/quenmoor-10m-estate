# Nordic1Inland Slip

Every change to a nordic1inland slip is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1inland slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| inland ref | str | 12 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| currency code | code | 3 |
| insured name | str | 60 |
| status code | code | 3 |
| priority | int | 3 |
| gross amount | dec | 15 |
| peril code | code | 4 |

Owner: Underwriting team.
