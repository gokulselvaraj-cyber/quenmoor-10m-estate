# Apac Inland Peril

The apac inland peril is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac inland peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| inland ref | str | 12 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| effective date | date | 8 |
| expiry date | date | 8 |
| currency code | code | 3 |
| port of loading | str | 5 |
| created ts | ts | 26 |

Owner: Underwriting team.
