# Apac1Liability Container

The apac1liability container is created when the broker binds cover and is closed once the final settlement is posted.
The apac1liability container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| liability ref | str | 12 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| container count | int | 5 |
| currency code | code | 3 |
| surveyor ref | str | 12 |

Owner: Operations team.
