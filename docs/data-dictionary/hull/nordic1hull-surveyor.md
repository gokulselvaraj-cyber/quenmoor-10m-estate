# Nordic1Hull Surveyor

The nordic1hull surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1hull surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| hull ref | str | 16 |
| container count | int | 5 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
