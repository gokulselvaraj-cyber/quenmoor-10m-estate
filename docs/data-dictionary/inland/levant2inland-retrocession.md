# Levant2Inland Retrocession

The levant2inland retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2inland retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| inland ref | str | 16 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| line count | int | 5 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| approved flag | bool | 1 |

Owner: Claims team.
