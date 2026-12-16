# Emea Offshore Policy

The emea offshore policy is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea offshore policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| offshore ref | str | 10 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Finance team.
