# Gulf1Marine Incident

Finance reconciles the gulf1marine incident totals against the ledger at the end of each period.
The gulf1marine incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| marine ref | str | 12 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| contact email | str | 80 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| line count | int | 5 |
| container count | int | 5 |

Owner: Finance team.
