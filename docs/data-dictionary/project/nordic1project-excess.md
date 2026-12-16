# Nordic1Project Excess

Every change to a nordic1project excess is written to the audit table with the user id and a timestamp.
The nordic1project excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| project ref | str | 12 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| effective date | date | 8 |
| voyage ref | str | 16 |

Owner: Claims team.
