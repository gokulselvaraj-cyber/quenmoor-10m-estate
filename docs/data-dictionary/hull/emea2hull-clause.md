# Emea2Hull Clause

The emea2hull clause is created when the broker binds cover and is closed once the final settlement is posted.
The emea2hull clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| hull ref | str | 12 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| status code | code | 3 |
| insured name | str | 60 |
| peril code | code | 4 |
| created ts | ts | 26 |

Owner: Reinsurance team.
