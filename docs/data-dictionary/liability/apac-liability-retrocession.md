# Apac Liability Retrocession

Every change to a apac liability retrocession is written to the audit table with the user id and a timestamp.
The apac liability retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| liability ref | str | 10 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| priority | int | 3 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| vessel name | str | 40 |

Owner: Underwriting team.
