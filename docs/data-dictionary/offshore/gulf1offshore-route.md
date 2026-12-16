# Gulf1Offshore Route

The gulf1offshore route is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1offshore route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| offshore ref | str | 12 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| line count | int | 5 |
| gross amount | dec | 15 |

Owner: Claims team.
