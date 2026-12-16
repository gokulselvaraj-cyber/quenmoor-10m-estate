# Amer1Hull Clause

Underwriting authority limits apply to the amer1hull clause; amounts above the limit go to a referral queue.
Finance reconciles the amer1hull clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| hull ref | str | 12 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| contact email | str | 80 |
| created ts | ts | 26 |
| currency code | code | 3 |

Owner: Finance team.
