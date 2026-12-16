# Baltic1Transit Depot

The baltic1transit depot is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1transit depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| transit ref | str | 10 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| line count | int | 5 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| currency code | code | 3 |

Owner: Reinsurance team.
