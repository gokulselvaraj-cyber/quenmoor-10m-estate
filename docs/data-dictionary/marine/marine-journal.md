# Marine Journal

The marine journal is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a marine journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| marine ref | str | 16 |
| country code | code | 2 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| status code | code | 3 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Claims team.
