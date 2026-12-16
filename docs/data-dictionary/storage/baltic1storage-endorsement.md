# Baltic1Storage Endorsement

Every change to a baltic1storage endorsement is written to the audit table with the user id and a timestamp.
The baltic1storage endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| storage ref | str | 10 |
| voyage ref | str | 16 |
| created by | str | 12 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| rate pct | dec | 7 |

Owner: Claims team.
