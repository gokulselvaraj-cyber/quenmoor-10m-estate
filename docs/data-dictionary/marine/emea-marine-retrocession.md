# Emea Marine Retrocession

Every change to a emea marine retrocession is written to the audit table with the user id and a timestamp.
The emea marine retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| marine ref | str | 10 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Operations team.
