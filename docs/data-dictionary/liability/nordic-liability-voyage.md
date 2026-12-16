# Nordic Liability Voyage

Finance reconciles the nordic liability voyage totals against the ledger at the end of each period.
The nordic liability voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| liability ref | str | 12 |
| status code | code | 3 |
| created by | str | 12 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| line count | int | 5 |
| contact email | str | 80 |

Owner: Operations team.
