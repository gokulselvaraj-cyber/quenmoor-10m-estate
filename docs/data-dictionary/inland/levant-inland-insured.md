# Levant Inland Insured

Finance reconciles the levant inland insured totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant inland insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| inland ref | str | 12 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| contact email | str | 80 |
| priority | int | 3 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| broker ref | str | 14 |
| country code | code | 2 |
| container count | int | 5 |

Owner: Finance team.
