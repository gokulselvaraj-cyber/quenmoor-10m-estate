# Nordic Inland Container

The nordic inland container is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic inland container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| inland ref | str | 12 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| priority | int | 3 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |

Owner: Operations team.
