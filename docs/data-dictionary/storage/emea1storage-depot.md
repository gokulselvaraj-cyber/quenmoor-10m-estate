# Emea1Storage Depot

Finance reconciles the emea1storage depot totals against the ledger at the end of each period.
The emea1storage depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| storage ref | str | 10 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| status code | code | 3 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
