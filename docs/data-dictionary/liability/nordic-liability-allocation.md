# Nordic Liability Allocation

The nordic liability allocation is created when the broker binds cover and is closed once the final settlement is posted.
The nordic liability allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| liability ref | str | 12 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| country code | code | 2 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| created by | str | 12 |

Owner: Finance team.
