# Nordic Liability Certificate

The nightly batch picks up open nordic liability certificate records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic liability certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| liability ref | str | 10 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| quantity | int | 9 |
| currency code | code | 3 |
| treaty ref | str | 12 |

Owner: Claims team.
