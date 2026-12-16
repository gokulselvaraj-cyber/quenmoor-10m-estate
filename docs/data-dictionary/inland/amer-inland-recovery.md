# Amer Inland Recovery

Finance reconciles the amer inland recovery totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer inland recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| inland ref | str | 10 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| line count | int | 5 |
| net amount | dec | 15 |
| quantity | int | 9 |
| status code | code | 3 |
| container count | int | 5 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
