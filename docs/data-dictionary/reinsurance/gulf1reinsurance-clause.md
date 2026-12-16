# Gulf1Reinsurance Clause

Finance reconciles the gulf1reinsurance clause totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1reinsurance clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| reinsurance ref | str | 16 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| status code | code | 3 |

Owner: Claims team.
