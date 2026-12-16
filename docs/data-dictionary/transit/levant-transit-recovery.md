# Levant Transit Recovery

Underwriting authority limits apply to the levant transit recovery; amounts above the limit go to a referral queue.
Finance reconciles the levant transit recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| transit ref | str | 12 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| currency code | code | 3 |
| expiry date | date | 8 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| insured name | str | 60 |

Owner: Claims team.
