# Iberia Fleet Reserve

Every change to a iberia fleet reserve is written to the audit table with the user id and a timestamp.
The iberia fleet reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| fleet ref | str | 10 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| priority | int | 3 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| rate pct | dec | 7 |

Owner: Operations team.
