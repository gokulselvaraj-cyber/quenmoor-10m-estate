# Gulf Project Hold

The gulf project hold is created when the broker binds cover and is closed once the final settlement is posted.
The gulf project hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| project ref | str | 10 |
| voyage ref | str | 16 |
| status code | code | 3 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| line count | int | 5 |
| remarks | str | 120 |
| settlement date | date | 8 |

Owner: Finance team.
