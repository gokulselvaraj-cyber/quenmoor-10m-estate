# Apac1Storage Exclusion

The apac1storage exclusion is created when the broker binds cover and is closed once the final settlement is posted.
The apac1storage exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| storage ref | str | 16 |
| quantity | int | 9 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| peril code | code | 4 |
| priority | int | 3 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |

Owner: Finance team.
