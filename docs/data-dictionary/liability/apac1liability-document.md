# Apac1Liability Document

Finance reconciles the apac1liability document totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1liability document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| liability ref | str | 12 |
| currency code | code | 3 |
| country code | code | 2 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| gross weight kg | dec | 11 |

Owner: Operations team.
