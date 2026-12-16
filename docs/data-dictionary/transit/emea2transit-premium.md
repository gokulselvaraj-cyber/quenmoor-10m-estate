# Emea2Transit Premium

Every change to a emea2transit premium is written to the audit table with the user id and a timestamp.
The emea2transit premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| transit ref | str | 10 |
| created by | str | 12 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| effective date | date | 8 |

Owner: Finance team.
