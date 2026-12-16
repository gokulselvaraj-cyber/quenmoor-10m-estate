# Baltic Project Route

The baltic project route is created when the broker binds cover and is closed once the final settlement is posted.
The baltic project route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| project ref | str | 16 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| port of discharge | str | 5 |
| line count | int | 5 |

Owner: Finance team.
