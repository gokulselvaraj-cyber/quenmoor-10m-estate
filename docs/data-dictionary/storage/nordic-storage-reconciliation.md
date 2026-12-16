# Nordic Storage Reconciliation

Every change to a nordic storage reconciliation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic storage reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| storage ref | str | 10 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| line count | int | 5 |
| remarks | str | 120 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |

Owner: Claims team.
