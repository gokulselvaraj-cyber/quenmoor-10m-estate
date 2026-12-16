# Nordic Inland Quote

The nordic inland quote is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic inland quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| inland ref | str | 12 |
| remarks | str | 120 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| country code | code | 2 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| created by | str | 12 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
