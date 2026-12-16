# Baltic Storage Renewal

Every change to a baltic storage renewal is written to the audit table with the user id and a timestamp.
The baltic storage renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| storage ref | str | 12 |
| created ts | ts | 26 |
| container count | int | 5 |
| currency code | code | 3 |
| created by | str | 12 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| rate pct | dec | 7 |

Owner: Finance team.
