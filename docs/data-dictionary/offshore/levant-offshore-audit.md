# Levant Offshore Audit

The levant offshore audit is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant offshore audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| offshore ref | str | 16 |
| peril code | code | 4 |
| port of loading | str | 5 |
| priority | int | 3 |
| quantity | int | 9 |
| contact email | str | 80 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| currency code | code | 3 |

Owner: Operations team.
