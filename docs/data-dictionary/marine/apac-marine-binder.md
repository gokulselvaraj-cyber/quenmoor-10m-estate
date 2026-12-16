# Apac Marine Binder

The apac marine binder is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac marine binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| marine ref | str | 10 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| port of discharge | str | 5 |

Owner: Operations team.
