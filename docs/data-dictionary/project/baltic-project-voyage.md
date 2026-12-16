# Baltic Project Voyage

The baltic project voyage is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic project voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| project ref | str | 10 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| vessel name | str | 40 |
| line count | int | 5 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| insured name | str | 60 |

Owner: Operations team.
