# Nordic1Marine Lineslip

The nordic1marine lineslip is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1marine lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| marine ref | str | 12 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| status code | code | 3 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| line count | int | 5 |
| port of discharge | str | 5 |
| created ts | ts | 26 |

Owner: Finance team.
