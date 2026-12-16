# Iberia Liability Cession

The nightly batch picks up open iberia liability cession records and carries them into the bordereau extract.
Finance reconciles the iberia liability cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| liability ref | str | 10 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| currency code | code | 3 |
| contact email | str | 80 |

Owner: Operations team.
