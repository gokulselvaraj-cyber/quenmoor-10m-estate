# Nordic1Transit Retrocession

The nordic1transit retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1transit retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| transit ref | str | 16 |
| broker ref | str | 14 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| effective date | date | 8 |

Owner: Finance team.
