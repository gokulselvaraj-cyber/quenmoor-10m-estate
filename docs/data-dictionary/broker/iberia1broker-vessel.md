# Iberia1Broker Vessel

Every change to a iberia1broker vessel is written to the audit table with the user id and a timestamp.
The iberia1broker vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| broker ref | str | 12 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| line count | int | 5 |

Owner: Operations team.
