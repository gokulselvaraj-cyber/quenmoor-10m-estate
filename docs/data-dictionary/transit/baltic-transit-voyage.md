# Baltic Transit Voyage

The baltic transit voyage is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic transit voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| transit ref | str | 12 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| peril code | code | 4 |
| container count | int | 5 |
| currency code | code | 3 |
| port of discharge | str | 5 |

Owner: Underwriting team.
