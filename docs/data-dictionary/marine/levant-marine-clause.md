# Levant Marine Clause

The levant marine clause is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant marine clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| marine ref | str | 10 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |

Owner: Underwriting team.
