# Levant Liability Exclusion

Finance reconciles the levant liability exclusion totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant liability exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| liability ref | str | 12 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
