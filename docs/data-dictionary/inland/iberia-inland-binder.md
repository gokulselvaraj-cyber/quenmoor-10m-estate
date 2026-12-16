# Iberia Inland Binder

The iberia inland binder is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia inland binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| inland ref | str | 16 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| created by | str | 12 |
| insured name | str | 60 |
| effective date | date | 8 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| quantity | int | 9 |

Owner: Finance team.
