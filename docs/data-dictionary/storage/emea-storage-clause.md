# Emea Storage Clause

Finance reconciles the emea storage clause totals against the ledger at the end of each period.
The emea storage clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| storage ref | str | 16 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| deductible amount | dec | 15 |

Owner: Claims team.
