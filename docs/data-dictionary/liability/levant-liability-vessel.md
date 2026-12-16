# Levant Liability Vessel

Every change to a levant liability vessel is written to the audit table with the user id and a timestamp.
The levant liability vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| liability ref | str | 16 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |

Owner: Claims team.
