# Amer Storage Reconciliation

Underwriting authority limits apply to the amer storage reconciliation; amounts above the limit go to a referral queue.
The amer storage reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| storage ref | str | 12 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |

Owner: Claims team.
