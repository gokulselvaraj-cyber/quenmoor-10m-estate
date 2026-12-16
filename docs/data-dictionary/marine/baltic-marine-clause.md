# Baltic Marine Clause

Finance reconciles the baltic marine clause totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic marine clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| marine ref | str | 16 |
| status code | code | 3 |
| created by | str | 12 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| insured name | str | 60 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| priority | int | 3 |

Owner: Reinsurance team.
