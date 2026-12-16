# Levant2Project Insured

Finance reconciles the levant2project insured totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2project insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| project ref | str | 12 |
| created ts | ts | 26 |
| priority | int | 3 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| status code | code | 3 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| expiry date | date | 8 |

Owner: Claims team.
