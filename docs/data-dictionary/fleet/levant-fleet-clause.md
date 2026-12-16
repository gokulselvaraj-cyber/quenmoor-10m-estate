# Levant Fleet Clause

Every change to a levant fleet clause is written to the audit table with the user id and a timestamp.
The levant fleet clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| fleet ref | str | 10 |
| contact email | str | 80 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| effective date | date | 8 |

Owner: Operations team.
