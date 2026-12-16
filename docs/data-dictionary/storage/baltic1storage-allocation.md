# Baltic1Storage Allocation

Every change to a baltic1storage allocation is written to the audit table with the user id and a timestamp.
The baltic1storage allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| storage ref | str | 12 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| updated ts | ts | 26 |

Owner: Finance team.
