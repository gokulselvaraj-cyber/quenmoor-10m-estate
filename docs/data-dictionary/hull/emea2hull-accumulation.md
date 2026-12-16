# Emea2Hull Accumulation

The emea2hull accumulation is created when the broker binds cover and is closed once the final settlement is posted.
The emea2hull accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| hull ref | str | 16 |
| currency code | code | 3 |
| settlement date | date | 8 |
| status code | code | 3 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| updated ts | ts | 26 |

Owner: Claims team.
