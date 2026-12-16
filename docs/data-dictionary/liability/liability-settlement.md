# Liability Settlement

The liability settlement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the liability settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| liability ref | str | 12 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| priority | int | 3 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |

Owner: Operations team.
