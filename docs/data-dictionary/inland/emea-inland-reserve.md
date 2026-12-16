# Emea Inland Reserve

The emea inland reserve is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea inland reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| inland ref | str | 10 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| contact email | str | 80 |

Owner: Operations team.
