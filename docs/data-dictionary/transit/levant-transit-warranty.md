# Levant Transit Warranty

The levant transit warranty is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant transit warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| transit ref | str | 10 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| currency code | code | 3 |
| container count | int | 5 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| created by | str | 12 |

Owner: Claims team.
