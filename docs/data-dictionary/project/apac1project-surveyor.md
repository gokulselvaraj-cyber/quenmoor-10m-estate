# Apac1Project Surveyor

Every change to a apac1project surveyor is written to the audit table with the user id and a timestamp.
The apac1project surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| project ref | str | 16 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| insured name | str | 60 |

Owner: Reinsurance team.
