# Project Payment

The project payment is created when the broker binds cover and is closed once the final settlement is posted.
The project payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| project ref | str | 16 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| updated ts | ts | 26 |

Owner: Finance team.
