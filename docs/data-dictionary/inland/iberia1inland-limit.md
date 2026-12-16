# Iberia1Inland Limit

The iberia1inland limit is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1inland limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| inland ref | str | 12 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| container count | int | 5 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| status code | code | 3 |

Owner: Claims team.
