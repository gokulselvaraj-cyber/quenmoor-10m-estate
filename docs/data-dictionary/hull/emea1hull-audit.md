# Emea1Hull Audit

Finance reconciles the emea1hull audit totals against the ledger at the end of each period.
The emea1hull audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| hull ref | str | 16 |
| contact email | str | 80 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| cargo class | code | 4 |
| created by | str | 12 |

Owner: Operations team.
