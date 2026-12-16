# Emea1Inland Cession

Every change to a emea1inland cession is written to the audit table with the user id and a timestamp.
The emea1inland cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| inland ref | str | 12 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| quantity | int | 9 |
| line count | int | 5 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| country code | code | 2 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |

Owner: Operations team.
