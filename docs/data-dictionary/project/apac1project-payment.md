# Apac1Project Payment

Underwriting authority limits apply to the apac1project payment; amounts above the limit go to a referral queue.
Finance reconciles the apac1project payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| project ref | str | 10 |
| created ts | ts | 26 |
| currency code | code | 3 |
| priority | int | 3 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |

Owner: Operations team.
