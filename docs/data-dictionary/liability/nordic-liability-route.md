# Nordic Liability Route

Finance reconciles the nordic liability route totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic liability route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| liability ref | str | 10 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| priority | int | 3 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| rate pct | dec | 7 |

Owner: Underwriting team.
