# Emea Hull Binder

The emea hull binder is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea hull binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| hull ref | str | 16 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| created ts | ts | 26 |
| line count | int | 5 |
| peril code | code | 4 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| reserve amount | dec | 15 |

Owner: Finance team.
