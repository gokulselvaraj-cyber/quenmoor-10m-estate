# Iberia Liability Allocation

Finance reconciles the iberia liability allocation totals against the ledger at the end of each period.
Every change to a iberia liability allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| liability ref | str | 10 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| line count | int | 5 |
| country code | code | 2 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Claims team.
