# Levant Broker Bordereau

The levant broker bordereau is created when the broker binds cover and is closed once the final settlement is posted.
The levant broker bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| broker ref | str | 12 |
| insured name | str | 60 |
| settlement date | date | 8 |
| currency code | code | 3 |
| container count | int | 5 |
| status code | code | 3 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| priority | int | 3 |

Owner: Operations team.
