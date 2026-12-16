# Iberia1Inland Settlement

The iberia1inland settlement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1inland settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| inland ref | str | 16 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| insured name | str | 60 |
| contact email | str | 80 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Claims team.
