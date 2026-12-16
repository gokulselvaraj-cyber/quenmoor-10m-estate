# Apac1Broker Binder

Finance reconciles the apac1broker binder totals against the ledger at the end of each period.
The apac1broker binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| broker ref | str | 10 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| country code | code | 2 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| contact email | str | 80 |

Owner: Underwriting team.
