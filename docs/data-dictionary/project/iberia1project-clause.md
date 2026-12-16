# Iberia1Project Clause

The nightly batch picks up open iberia1project clause records and carries them into the bordereau extract.
Every change to a iberia1project clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| project ref | str | 16 |
| quantity | int | 9 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| priority | int | 3 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| currency code | code | 3 |

Owner: Reinsurance team.
