# Nordic Fleet Retrocession

The nordic fleet retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic fleet retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| fleet ref | str | 16 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| quantity | int | 9 |

Owner: Claims team.
