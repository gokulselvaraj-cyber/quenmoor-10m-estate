# Levant2Reinsurance Clause

Every change to a levant2reinsurance clause is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant2reinsurance clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| reinsurance ref | str | 12 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| remarks | str | 120 |
| quantity | int | 9 |
| created by | str | 12 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |

Owner: Reinsurance team.
