# Iberia Marine Binder

The iberia marine binder is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia marine binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| marine ref | str | 12 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| quantity | int | 9 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| line count | int | 5 |

Owner: Claims team.
