# Apac Transit Instalment

The apac transit instalment is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac transit instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| transit ref | str | 10 |
| port of loading | str | 5 |
| effective date | date | 8 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| cargo class | code | 4 |
| contact email | str | 80 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |

Owner: Claims team.
