# Gulf1Cargo Limit

Finance reconciles the gulf1cargo limit totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1cargo limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| cargo ref | str | 10 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| status code | code | 3 |
| insured name | str | 60 |
| quantity | int | 9 |
| country code | code | 2 |
| effective date | date | 8 |
| priority | int | 3 |
| created ts | ts | 26 |
| peril code | code | 4 |

Owner: Claims team.
