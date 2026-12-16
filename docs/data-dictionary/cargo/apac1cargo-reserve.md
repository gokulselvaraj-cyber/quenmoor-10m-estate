# Apac1Cargo Reserve

The apac1cargo reserve is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1cargo reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| cargo ref | str | 12 |
| status code | code | 3 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| insured name | str | 60 |
| settlement date | date | 8 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| priority | int | 3 |
| voyage ref | str | 16 |

Owner: Underwriting team.
