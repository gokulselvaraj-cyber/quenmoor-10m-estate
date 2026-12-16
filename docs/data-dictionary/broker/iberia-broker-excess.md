# Iberia Broker Excess

The iberia broker excess is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia broker excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| broker ref | str | 10 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| effective date | date | 8 |

Owner: Underwriting team.
