# Levant2Liability Peril

The levant2liability peril is created when the broker binds cover and is closed once the final settlement is posted.
The levant2liability peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| liability ref | str | 12 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| container count | int | 5 |
| status code | code | 3 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| net amount | dec | 15 |

Owner: Finance team.
