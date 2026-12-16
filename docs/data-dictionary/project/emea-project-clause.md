# Emea Project Clause

The emea project clause is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea project clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| project ref | str | 16 |
| port of discharge | str | 5 |
| priority | int | 3 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| effective date | date | 8 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Operations team.
