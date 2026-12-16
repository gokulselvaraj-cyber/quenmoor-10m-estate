# Apac1Reinsurance Settlement

Finance reconciles the apac1reinsurance settlement totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1reinsurance settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| reinsurance ref | str | 12 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| insured name | str | 60 |
| priority | int | 3 |
| effective date | date | 8 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| line count | int | 5 |

Owner: Finance team.
