# Gulf1Project Limit

The gulf1project limit is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1project limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| project ref | str | 12 |
| quantity | int | 9 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| currency code | code | 3 |

Owner: Finance team.
