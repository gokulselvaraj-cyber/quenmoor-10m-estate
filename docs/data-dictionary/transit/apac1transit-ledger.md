# Apac1Transit Ledger

Every change to a apac1transit ledger is written to the audit table with the user id and a timestamp.
The apac1transit ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| transit ref | str | 12 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| created ts | ts | 26 |

Owner: Claims team.
