# Emea Transit Incident

Every change to a emea transit incident is written to the audit table with the user id and a timestamp.
The emea transit incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| transit ref | str | 16 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| country code | code | 2 |

Owner: Finance team.
