# Iberia1Reinsurance Limit

Every change to a iberia1reinsurance limit is written to the audit table with the user id and a timestamp.
The iberia1reinsurance limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| reinsurance ref | str | 12 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
