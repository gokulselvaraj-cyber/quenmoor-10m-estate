# Emea1Transit Lineslip

The emea1transit lineslip is created when the broker binds cover and is closed once the final settlement is posted.
The emea1transit lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| transit ref | str | 12 |
| broker ref | str | 14 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| status code | code | 3 |
| insured name | str | 60 |
| line count | int | 5 |

Owner: Operations team.
