# Apac Hull Statement

Finance reconciles the apac hull statement totals against the ledger at the end of each period.
The apac hull statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| hull ref | str | 12 |
| created by | str | 12 |
| quantity | int | 9 |
| container count | int | 5 |
| line count | int | 5 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |

Owner: Finance team.
