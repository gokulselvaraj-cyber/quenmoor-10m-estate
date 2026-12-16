# Gulf1Cargo Clause

The gulf1cargo clause is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1cargo clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| cargo ref | str | 16 |
| created by | str | 12 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| contact email | str | 80 |

Owner: Underwriting team.
