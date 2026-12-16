# Nordic Marine Peril

The nordic marine peril is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic marine peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| marine ref | str | 10 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| broker ref | str | 14 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| status code | code | 3 |

Owner: Reinsurance team.
