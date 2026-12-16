# Emea1Liability Commission

Every change to a emea1liability commission is written to the audit table with the user id and a timestamp.
The emea1liability commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| liability ref | str | 12 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| expiry date | date | 8 |
| created by | str | 12 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
