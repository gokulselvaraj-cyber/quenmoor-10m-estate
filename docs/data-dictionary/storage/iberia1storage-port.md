# Iberia1Storage Port

Finance reconciles the iberia1storage port totals against the ledger at the end of each period.
The iberia1storage port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| storage ref | str | 12 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| peril code | code | 4 |
| settlement date | date | 8 |
| priority | int | 3 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |

Owner: Claims team.
