# Levant Marine Audit

The levant marine audit is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant marine audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| marine ref | str | 10 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| created ts | ts | 26 |

Owner: Claims team.
