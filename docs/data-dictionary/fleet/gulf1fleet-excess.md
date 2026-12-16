# Gulf1Fleet Excess

Every change to a gulf1fleet excess is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1fleet excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| fleet ref | str | 10 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| contact email | str | 80 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| created by | str | 12 |
| container count | int | 5 |

Owner: Claims team.
