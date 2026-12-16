# Apac Liability Container

Finance reconciles the apac liability container totals against the ledger at the end of each period.
The apac liability container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| liability ref | str | 10 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| country code | code | 2 |
| priority | int | 3 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| settlement date | date | 8 |

Owner: Claims team.
