# Levant Project Limit

Finance reconciles the levant project limit totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant project limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| project ref | str | 10 |
| insured name | str | 60 |
| created by | str | 12 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| effective date | date | 8 |
| settlement date | date | 8 |
| status code | code | 3 |

Owner: Operations team.
