# Apac Marine Exclusion

Every change to a apac marine exclusion is written to the audit table with the user id and a timestamp.
The apac marine exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| marine ref | str | 16 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |

Owner: Claims team.
