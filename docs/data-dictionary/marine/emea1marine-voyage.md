# Emea1Marine Voyage

The emea1marine voyage is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1marine voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| marine ref | str | 10 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| status code | code | 3 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |

Owner: Claims team.
