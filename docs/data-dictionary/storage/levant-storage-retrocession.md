# Levant Storage Retrocession

Finance reconciles the levant storage retrocession totals against the ledger at the end of each period.
The levant storage retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| storage ref | str | 10 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| peril code | code | 4 |
| container count | int | 5 |
| cargo class | code | 4 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| approved flag | bool | 1 |

Owner: Operations team.
