# Baltic1Transit Allocation

Underwriting authority limits apply to the baltic1transit allocation; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1transit allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| transit ref | str | 12 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| created by | str | 12 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| settlement date | date | 8 |

Owner: Operations team.
