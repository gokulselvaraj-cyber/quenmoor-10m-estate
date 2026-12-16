# Nordic1Hull Binder

Every change to a nordic1hull binder is written to the audit table with the user id and a timestamp.
The nordic1hull binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| hull ref | str | 10 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| line count | int | 5 |

Owner: Claims team.
