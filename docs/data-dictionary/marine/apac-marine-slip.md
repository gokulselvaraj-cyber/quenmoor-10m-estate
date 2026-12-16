# Apac Marine Slip

Every change to a apac marine slip is written to the audit table with the user id and a timestamp.
The apac marine slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| marine ref | str | 10 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| effective date | date | 8 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| status code | code | 3 |

Owner: Operations team.
