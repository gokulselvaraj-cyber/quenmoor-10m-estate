# Baltic1Broker Reserve

The baltic1broker reserve is created when the broker binds cover and is closed once the final settlement is posted.
The baltic1broker reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| broker ref | str | 16 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| port of loading | str | 5 |
| created by | str | 12 |
| container count | int | 5 |

Owner: Operations team.
