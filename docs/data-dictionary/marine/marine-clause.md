# Marine Clause

The nightly batch picks up open marine clause records and carries them into the bordereau extract.
Every change to a marine clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| marine ref | str | 12 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| created by | str | 12 |
| deductible amount | dec | 15 |

Owner: Operations team.
