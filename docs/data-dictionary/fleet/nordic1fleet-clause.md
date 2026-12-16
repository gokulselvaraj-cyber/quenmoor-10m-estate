# Nordic1Fleet Clause

Every change to a nordic1fleet clause is written to the audit table with the user id and a timestamp.
The nordic1fleet clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| fleet ref | str | 10 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| created by | str | 12 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| tax amount | dec | 13 |

Owner: Operations team.
