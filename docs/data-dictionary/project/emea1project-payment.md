# Emea1Project Payment

Every change to a emea1project payment is written to the audit table with the user id and a timestamp.
The emea1project payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| project ref | str | 10 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| peril code | code | 4 |
| quantity | int | 9 |

Owner: Operations team.
