# Levant Hull Insured

Every change to a levant hull insured is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant hull insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| hull ref | str | 16 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| container count | int | 5 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| created by | str | 12 |

Owner: Operations team.
