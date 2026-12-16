# Nordic Broker Inspection

Every change to a nordic broker inspection is written to the audit table with the user id and a timestamp.
The nordic broker inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| broker ref | str | 10 |
| country code | code | 2 |
| container count | int | 5 |
| created by | str | 12 |
| currency code | code | 3 |
| status code | code | 3 |
| peril code | code | 4 |
| remarks | str | 120 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| tax amount | dec | 13 |

Owner: Operations team.
