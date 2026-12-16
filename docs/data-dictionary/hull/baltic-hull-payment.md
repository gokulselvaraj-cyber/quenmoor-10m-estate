# Baltic Hull Payment

Every change to a baltic hull payment is written to the audit table with the user id and a timestamp.
The baltic hull payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| hull ref | str | 12 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| line count | int | 5 |
| insured name | str | 60 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| broker ref | str | 14 |

Owner: Claims team.
