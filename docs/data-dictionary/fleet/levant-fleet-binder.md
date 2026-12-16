# Levant Fleet Binder

Every change to a levant fleet binder is written to the audit table with the user id and a timestamp.
Every change to a levant fleet binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| fleet ref | str | 16 |
| container count | int | 5 |
| contact email | str | 80 |
| created ts | ts | 26 |
| quantity | int | 9 |
| settlement date | date | 8 |
| insured name | str | 60 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Claims team.
