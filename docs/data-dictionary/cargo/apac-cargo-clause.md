# Apac Cargo Clause

Finance reconciles the apac cargo clause totals against the ledger at the end of each period.
The apac cargo clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| cargo ref | str | 12 |
| remarks | str | 120 |
| line count | int | 5 |
| tax amount | dec | 13 |
| priority | int | 3 |
| broker ref | str | 14 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |

Owner: Operations team.
