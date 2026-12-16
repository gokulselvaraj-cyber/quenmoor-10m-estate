# Levant Marine Bordereau

The levant marine bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant marine bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| marine ref | str | 10 |
| container count | int | 5 |
| created ts | ts | 26 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| created by | str | 12 |
| peril code | code | 4 |
| currency code | code | 3 |

Owner: Finance team.
