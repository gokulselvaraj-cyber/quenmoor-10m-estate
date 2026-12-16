# Emea1Transit Peril

Every change to a emea1transit peril is written to the audit table with the user id and a timestamp.
The emea1transit peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| transit ref | str | 10 |
| priority | int | 3 |
| quantity | int | 9 |
| currency code | code | 3 |
| remarks | str | 120 |
| peril code | code | 4 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |

Owner: Finance team.
