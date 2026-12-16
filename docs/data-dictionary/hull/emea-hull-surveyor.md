# Emea Hull Surveyor

The emea hull surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea hull surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| hull ref | str | 16 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| country code | code | 2 |
| net amount | dec | 15 |
| priority | int | 3 |
| quantity | int | 9 |
| expiry date | date | 8 |
| vessel name | str | 40 |

Owner: Finance team.
