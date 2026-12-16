# Baltic Reinsurance Route

The baltic reinsurance route is created when the broker binds cover and is closed once the final settlement is posted.
The baltic reinsurance route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| reinsurance ref | str | 12 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| status code | code | 3 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| port of discharge | str | 5 |

Owner: Claims team.
