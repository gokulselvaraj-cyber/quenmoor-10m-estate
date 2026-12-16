# Cargo Adjuster

Every change to a cargo adjuster is written to the audit table with the user id and a timestamp.
Every change to a cargo adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| cargo ref | str | 16 |
| quantity | int | 9 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| created ts | ts | 26 |

Owner: Reinsurance team.
