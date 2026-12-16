# Levant2Storage Currency

The levant2storage currency is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2storage currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| storage ref | str | 10 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| created by | str | 12 |

Owner: Operations team.
