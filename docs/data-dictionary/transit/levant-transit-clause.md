# Levant Transit Clause

The nightly batch picks up open levant transit clause records and carries them into the bordereau extract.
Every change to a levant transit clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| transit ref | str | 10 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| country code | code | 2 |
| approved flag | bool | 1 |
| effective date | date | 8 |

Owner: Claims team.
