# Amer1Hull Premium

The amer1hull premium is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer1hull premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| hull ref | str | 10 |
| cargo class | code | 4 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| container count | int | 5 |
| status code | code | 3 |
| tax amount | dec | 13 |

Owner: Finance team.
