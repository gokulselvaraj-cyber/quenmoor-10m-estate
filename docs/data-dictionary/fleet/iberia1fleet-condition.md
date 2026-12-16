# Iberia1Fleet Condition

Underwriting authority limits apply to the iberia1fleet condition; amounts above the limit go to a referral queue.
Finance reconciles the iberia1fleet condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| fleet ref | str | 16 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| remarks | str | 120 |

Owner: Finance team.
