# Levant Project Audit

Finance reconciles the levant project audit totals against the ledger at the end of each period.
The levant project audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| project ref | str | 12 |
| quantity | int | 9 |
| status code | code | 3 |
| broker ref | str | 14 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| port of loading | str | 5 |

Owner: Claims team.
