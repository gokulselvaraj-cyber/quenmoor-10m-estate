# Cargo Reconciliation

Underwriting authority limits apply to the cargo reconciliation; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the cargo reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| cargo ref | str | 10 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| cargo class | code | 4 |
| status code | code | 3 |
| expiry date | date | 8 |
| voyage ref | str | 16 |

Owner: Underwriting team.
