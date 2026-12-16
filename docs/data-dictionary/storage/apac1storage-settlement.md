# Apac1Storage Settlement

The apac1storage settlement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1storage settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| storage ref | str | 16 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| created by | str | 12 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| deductible amount | dec | 15 |

Owner: Operations team.
