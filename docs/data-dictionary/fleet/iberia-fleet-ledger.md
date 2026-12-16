# Iberia Fleet Ledger

Finance reconciles the iberia fleet ledger totals against the ledger at the end of each period.
The iberia fleet ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| fleet ref | str | 12 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| priority | int | 3 |
| container count | int | 5 |
| settlement date | date | 8 |

Owner: Claims team.
