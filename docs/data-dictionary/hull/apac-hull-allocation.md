# Apac Hull Allocation

Underwriting authority limits apply to the apac hull allocation; amounts above the limit go to a referral queue.
The nightly batch picks up open apac hull allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| hull ref | str | 16 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| net amount | dec | 15 |

Owner: Operations team.
