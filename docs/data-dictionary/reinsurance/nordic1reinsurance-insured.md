# Nordic1Reinsurance Insured

The nordic1reinsurance insured is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1reinsurance insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| reinsurance ref | str | 10 |
| created by | str | 12 |
| priority | int | 3 |
| insured name | str | 60 |
| status code | code | 3 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| created ts | ts | 26 |

Owner: Claims team.
