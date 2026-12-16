# Apac Liability Policy

The apac liability policy is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac liability policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| liability ref | str | 12 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| created by | str | 12 |
| contact email | str | 80 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| priority | int | 3 |

Owner: Reinsurance team.
