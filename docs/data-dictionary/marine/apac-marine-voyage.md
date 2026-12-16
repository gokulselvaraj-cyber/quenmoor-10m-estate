# Apac Marine Voyage

The apac marine voyage is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac marine voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| marine ref | str | 16 |
| quantity | int | 9 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| contact email | str | 80 |

Owner: Reinsurance team.
