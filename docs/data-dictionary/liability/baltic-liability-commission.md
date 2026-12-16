# Baltic Liability Commission

The baltic liability commission is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic liability commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| liability ref | str | 10 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| currency code | code | 3 |
| container count | int | 5 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| country code | code | 2 |

Owner: Claims team.
