# Nordic1Inland Clause

Underwriting authority limits apply to the nordic1inland clause; amounts above the limit go to a referral queue.
Every change to a nordic1inland clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| inland ref | str | 16 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| priority | int | 3 |
| country code | code | 2 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| contact email | str | 80 |

Owner: Underwriting team.
