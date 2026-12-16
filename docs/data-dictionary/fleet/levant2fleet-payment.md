# Levant2Fleet Payment

Every change to a levant2fleet payment is written to the audit table with the user id and a timestamp.
Every change to a levant2fleet payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| fleet ref | str | 10 |
| voyage ref | str | 16 |
| container count | int | 5 |
| status code | code | 3 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| peril code | code | 4 |
| line count | int | 5 |
| currency code | code | 3 |

Owner: Operations team.
