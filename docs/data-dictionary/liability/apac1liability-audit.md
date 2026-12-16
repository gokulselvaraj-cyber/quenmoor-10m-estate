# Apac1Liability Audit

The apac1liability audit is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1liability audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| liability ref | str | 16 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| created by | str | 12 |
| net amount | dec | 15 |

Owner: Operations team.
