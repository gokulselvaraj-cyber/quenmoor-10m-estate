# Gulf1Offshore Clause

The gulf1offshore clause is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf1offshore clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| offshore ref | str | 12 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| contact email | str | 80 |
| effective date | date | 8 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| line count | int | 5 |
| deductible amount | dec | 15 |

Owner: Finance team.
