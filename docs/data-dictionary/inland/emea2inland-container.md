# Emea2Inland Container

Every change to a emea2inland container is written to the audit table with the user id and a timestamp.
The emea2inland container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| inland ref | str | 12 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| created by | str | 12 |
| line count | int | 5 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| gross amount | dec | 15 |

Owner: Claims team.
