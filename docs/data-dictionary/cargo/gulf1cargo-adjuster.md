# Gulf1Cargo Adjuster

Every change to a gulf1cargo adjuster is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1cargo adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| cargo ref | str | 10 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| created by | str | 12 |
| quantity | int | 9 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
