# Emea Inland Adjuster

The emea inland adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea inland adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| inland ref | str | 12 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| line count | int | 5 |
| port of loading | str | 5 |
| net amount | dec | 15 |

Owner: Operations team.
