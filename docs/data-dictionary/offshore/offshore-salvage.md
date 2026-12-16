# Offshore Salvage

Underwriting authority limits apply to the offshore salvage; amounts above the limit go to a referral queue.
Finance reconciles the offshore salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| offshore ref | str | 16 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| country code | code | 2 |
| net amount | dec | 15 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| priority | int | 3 |

Owner: Operations team.
