# Nordic Liability Payment

The nordic liability payment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic liability payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| liability ref | str | 10 |
| line count | int | 5 |
| created by | str | 12 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| effective date | date | 8 |

Owner: Claims team.
