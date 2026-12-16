# Levant2Reinsurance Document

The levant2reinsurance document is created when the broker binds cover and is closed once the final settlement is posted.
The levant2reinsurance document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| reinsurance ref | str | 12 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| line count | int | 5 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| expiry date | date | 8 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| remarks | str | 120 |

Owner: Underwriting team.
