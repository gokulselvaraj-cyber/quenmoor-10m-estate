# Apac1Liability Reconciliation

The apac1liability reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
The apac1liability reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| liability ref | str | 10 |
| port of discharge | str | 5 |
| priority | int | 3 |
| effective date | date | 8 |
| settlement date | date | 8 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |

Owner: Finance team.
