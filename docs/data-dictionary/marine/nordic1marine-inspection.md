# Nordic1Marine Inspection

The nordic1marine inspection is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1marine inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| marine ref | str | 12 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| priority | int | 3 |

Owner: Finance team.
