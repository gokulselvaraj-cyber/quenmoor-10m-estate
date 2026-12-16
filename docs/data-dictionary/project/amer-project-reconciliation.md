# Amer Project Reconciliation

Underwriting authority limits apply to the amer project reconciliation; amounts above the limit go to a referral queue.
Every change to a amer project reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| project ref | str | 10 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| net amount | dec | 15 |
| created by | str | 12 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| voyage ref | str | 16 |

Owner: Finance team.
