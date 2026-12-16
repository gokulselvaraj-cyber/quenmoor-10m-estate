# Apac1Project Journal

The apac1project journal is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1project journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| project ref | str | 16 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| priority | int | 3 |
| port of loading | str | 5 |
| created by | str | 12 |
| status code | code | 3 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |

Owner: Finance team.
