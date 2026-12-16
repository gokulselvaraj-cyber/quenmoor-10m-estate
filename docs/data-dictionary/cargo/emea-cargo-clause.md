# Emea Cargo Clause

The emea cargo clause is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea cargo clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| cargo ref | str | 10 |
| insured name | str | 60 |
| remarks | str | 120 |
| currency code | code | 3 |
| status code | code | 3 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| broker ref | str | 14 |
| peril code | code | 4 |

Owner: Operations team.
