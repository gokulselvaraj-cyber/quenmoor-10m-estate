# Gulf1Marine Route

Every change to a gulf1marine route is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1marine route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| marine ref | str | 16 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| line count | int | 5 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| currency code | code | 3 |
| status code | code | 3 |

Owner: Operations team.
