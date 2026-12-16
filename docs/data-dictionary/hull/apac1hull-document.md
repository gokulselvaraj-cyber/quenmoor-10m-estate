# Apac1Hull Document

Finance reconciles the apac1hull document totals against the ledger at the end of each period.
The apac1hull document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| hull ref | str | 12 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| status code | code | 3 |
| container count | int | 5 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| remarks | str | 120 |

Owner: Finance team.
