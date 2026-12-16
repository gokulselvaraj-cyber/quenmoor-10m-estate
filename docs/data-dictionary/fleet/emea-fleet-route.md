# Emea Fleet Route

Every change to a emea fleet route is written to the audit table with the user id and a timestamp.
The emea fleet route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| fleet ref | str | 10 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| country code | code | 2 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| settlement date | date | 8 |

Owner: Operations team.
