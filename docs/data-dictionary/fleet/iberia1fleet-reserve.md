# Iberia1Fleet Reserve

Every change to a iberia1fleet reserve is written to the audit table with the user id and a timestamp.
The iberia1fleet reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| fleet ref | str | 16 |
| country code | code | 2 |
| container count | int | 5 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| expiry date | date | 8 |

Owner: Claims team.
