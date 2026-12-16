# Gulf1Reinsurance Rate

The gulf1reinsurance rate is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1reinsurance rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| reinsurance ref | str | 10 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| peril code | code | 4 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| broker ref | str | 14 |

Owner: Claims team.
