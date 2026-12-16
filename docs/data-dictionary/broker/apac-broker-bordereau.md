# Apac Broker Bordereau

The apac broker bordereau is created when the broker binds cover and is closed once the final settlement is posted.
The apac broker bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| broker ref | str | 16 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| effective date | date | 8 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| country code | code | 2 |
| container count | int | 5 |

Owner: Operations team.
