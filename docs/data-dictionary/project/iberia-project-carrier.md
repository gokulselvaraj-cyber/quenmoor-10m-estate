# Iberia Project Carrier

The iberia project carrier is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia project carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| project ref | str | 10 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| created by | str | 12 |
| container count | int | 5 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| effective date | date | 8 |

Owner: Claims team.
