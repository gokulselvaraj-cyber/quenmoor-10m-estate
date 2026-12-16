# Amer1Marine Vessel

The amer1marine vessel is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer1marine vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| marine ref | str | 16 |
| voyage ref | str | 16 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| created by | str | 12 |
| created ts | ts | 26 |
| treaty ref | str | 12 |

Owner: Claims team.
