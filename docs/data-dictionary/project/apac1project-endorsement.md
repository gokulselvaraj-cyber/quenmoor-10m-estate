# Apac1Project Endorsement

The apac1project endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1project endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| project ref | str | 12 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| settlement date | date | 8 |

Owner: Operations team.
