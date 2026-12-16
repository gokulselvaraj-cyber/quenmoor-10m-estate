# Levant Hull Port

The levant hull port is created when the broker binds cover and is closed once the final settlement is posted.
The levant hull port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| hull ref | str | 10 |
| container count | int | 5 |
| broker ref | str | 14 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| line count | int | 5 |

Owner: Finance team.
