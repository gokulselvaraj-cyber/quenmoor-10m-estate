# Iberia1Broker Policy

Every change to a iberia1broker policy is written to the audit table with the user id and a timestamp.
The iberia1broker policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| broker ref | str | 12 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| voyage ref | str | 16 |
| country code | code | 2 |
| peril code | code | 4 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| container count | int | 5 |
| port of discharge | str | 5 |

Owner: Claims team.
