# Nordic Project Limit

The nordic project limit is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic project limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| project ref | str | 16 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| created by | str | 12 |
| port of loading | str | 5 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| peril code | code | 4 |

Owner: Claims team.
