# Nordic1Liability Vessel

Underwriting authority limits apply to the nordic1liability vessel; amounts above the limit go to a referral queue.
Finance reconciles the nordic1liability vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| liability ref | str | 10 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| approved flag | bool | 1 |

Owner: Operations team.
