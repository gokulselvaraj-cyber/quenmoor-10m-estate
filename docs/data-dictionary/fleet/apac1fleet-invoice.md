# Apac1Fleet Invoice

Finance reconciles the apac1fleet invoice totals against the ledger at the end of each period.
The apac1fleet invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| fleet ref | str | 12 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| priority | int | 3 |
| container count | int | 5 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| remarks | str | 120 |

Owner: Finance team.
