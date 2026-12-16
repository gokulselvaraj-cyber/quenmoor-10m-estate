# Amer Fleet Currency

The amer fleet currency is created when the broker binds cover and is closed once the final settlement is posted.
The amer fleet currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| fleet ref | str | 10 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Claims team.
