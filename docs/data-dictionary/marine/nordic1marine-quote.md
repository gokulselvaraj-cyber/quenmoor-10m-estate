# Nordic1Marine Quote

The nordic1marine quote is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1marine quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| marine ref | str | 16 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| broker ref | str | 14 |
| insured name | str | 60 |

Owner: Operations team.
