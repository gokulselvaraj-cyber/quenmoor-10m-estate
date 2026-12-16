# Gulf Inland Clause

Every change to a gulf inland clause is written to the audit table with the user id and a timestamp.
Every change to a gulf inland clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| inland ref | str | 16 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| created by | str | 12 |
| priority | int | 3 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |

Owner: Underwriting team.
