# Apac Transit Vessel

The apac transit vessel is created when the broker binds cover and is closed once the final settlement is posted.
The apac transit vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| transit ref | str | 10 |
| broker ref | str | 14 |
| priority | int | 3 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| container count | int | 5 |
| contact email | str | 80 |

Owner: Finance team.
