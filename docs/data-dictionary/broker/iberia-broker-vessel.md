# Iberia Broker Vessel

The iberia broker vessel is created when the broker binds cover and is closed once the final settlement is posted.
The iberia broker vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| broker ref | str | 10 |
| approved flag | bool | 1 |
| container count | int | 5 |
| quantity | int | 9 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| contact email | str | 80 |
| priority | int | 3 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |

Owner: Claims team.
