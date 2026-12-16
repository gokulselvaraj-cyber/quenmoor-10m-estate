# Gulf1Inland Insured

The gulf1inland insured is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1inland insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| inland ref | str | 10 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| container count | int | 5 |

Owner: Operations team.
