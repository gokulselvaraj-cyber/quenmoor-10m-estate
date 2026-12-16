# Nordic Transit Excess

The nordic transit excess is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic transit excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| transit ref | str | 16 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| quantity | int | 9 |

Owner: Finance team.
