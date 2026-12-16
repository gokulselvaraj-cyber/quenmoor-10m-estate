# Apac Storage Excess

Every change to a apac storage excess is written to the audit table with the user id and a timestamp.
The apac storage excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| storage ref | str | 10 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| created ts | ts | 26 |
| status code | code | 3 |

Owner: Finance team.
