# Amer Fleet Rate

The amer fleet rate is created when the broker binds cover and is closed once the final settlement is posted.
The amer fleet rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| fleet ref | str | 10 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| line count | int | 5 |
| cargo class | code | 4 |
| country code | code | 2 |
| gross amount | dec | 15 |

Owner: Finance team.
