# Hull Lineslip

The hull lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a hull lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| hull ref | str | 10 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| currency code | code | 3 |

Owner: Finance team.
