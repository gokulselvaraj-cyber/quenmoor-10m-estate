# Reinsurance Clause

Finance reconciles the reinsurance clause totals against the ledger at the end of each period.
The reinsurance clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| reinsurance ref | str | 10 |
| settlement date | date | 8 |
| remarks | str | 120 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |

Owner: Underwriting team.
