# Apac Fleet Treaty

Finance reconciles the apac fleet treaty totals against the ledger at the end of each period.
The apac fleet treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| fleet ref | str | 16 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| approved flag | bool | 1 |

Owner: Operations team.
