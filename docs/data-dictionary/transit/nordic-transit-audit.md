# Nordic Transit Audit

Finance reconciles the nordic transit audit totals against the ledger at the end of each period.
The nordic transit audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| transit ref | str | 12 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| created by | str | 12 |
| settlement date | date | 8 |
| remarks | str | 120 |
| container count | int | 5 |
| reserve amount | dec | 15 |

Owner: Operations team.
