# Apac1Inland Incident

Every change to a apac1inland incident is written to the audit table with the user id and a timestamp.
The apac1inland incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| inland ref | str | 12 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
