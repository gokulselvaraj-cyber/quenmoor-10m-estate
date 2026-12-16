# Apac Cargo Currency

Finance reconciles the apac cargo currency totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac cargo currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| cargo ref | str | 12 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| status code | code | 3 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| priority | int | 3 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
