# Apac1Storage Lineslip

The apac1storage lineslip is created when the broker binds cover and is closed once the final settlement is posted.
The apac1storage lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| storage ref | str | 10 |
| voyage ref | str | 16 |
| country code | code | 2 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| updated ts | ts | 26 |

Owner: Underwriting team.
