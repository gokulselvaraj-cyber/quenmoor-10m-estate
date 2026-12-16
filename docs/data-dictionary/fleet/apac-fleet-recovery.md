# Apac Fleet Recovery

Finance reconciles the apac fleet recovery totals against the ledger at the end of each period.
The apac fleet recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| fleet ref | str | 16 |
| port of loading | str | 5 |
| container count | int | 5 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| settlement date | date | 8 |

Owner: Underwriting team.
