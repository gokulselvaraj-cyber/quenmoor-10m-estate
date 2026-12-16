# Emea Liability Payment

Every change to a emea liability payment is written to the audit table with the user id and a timestamp.
The emea liability payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| liability ref | str | 12 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| status code | code | 3 |
| peril code | code | 4 |
| net amount | dec | 15 |

Owner: Claims team.
