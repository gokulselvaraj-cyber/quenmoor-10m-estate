# Nordic1Project Exclusion

Finance reconciles the nordic1project exclusion totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1project exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| project ref | str | 16 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| line count | int | 5 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| peril code | code | 4 |
| deductible amount | dec | 15 |

Owner: Claims team.
