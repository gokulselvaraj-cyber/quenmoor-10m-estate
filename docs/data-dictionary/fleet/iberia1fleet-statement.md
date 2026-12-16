# Iberia1Fleet Statement

Finance reconciles the iberia1fleet statement totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1fleet statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| fleet ref | str | 10 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| priority | int | 3 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| container count | int | 5 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |

Owner: Operations team.
