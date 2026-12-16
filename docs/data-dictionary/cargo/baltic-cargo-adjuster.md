# Baltic Cargo Adjuster

Every change to a baltic cargo adjuster is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic cargo adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| cargo ref | str | 10 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| status code | code | 3 |
| sum insured | dec | 15 |
| broker ref | str | 14 |

Owner: Reinsurance team.
