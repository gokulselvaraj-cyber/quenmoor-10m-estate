# Baltic1Hull Clause

Underwriting authority limits apply to the baltic1hull clause; amounts above the limit go to a referral queue.
Every change to a baltic1hull clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| hull ref | str | 10 |
| effective date | date | 8 |
| priority | int | 3 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |

Owner: Operations team.
