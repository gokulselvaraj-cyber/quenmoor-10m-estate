# Apac1Fleet Surveyor

The apac1fleet surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1fleet surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| fleet ref | str | 12 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| country code | code | 2 |
| updated ts | ts | 26 |
| priority | int | 3 |
| contact email | str | 80 |
| broker ref | str | 14 |
| status code | code | 3 |
| cargo class | code | 4 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
