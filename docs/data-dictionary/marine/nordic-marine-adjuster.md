# Nordic Marine Adjuster

The nordic marine adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic marine adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| marine ref | str | 12 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| container count | int | 5 |
| country code | code | 2 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |

Owner: Operations team.
