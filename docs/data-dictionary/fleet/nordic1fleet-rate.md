# Nordic1Fleet Rate

The nightly batch picks up open nordic1fleet rate records and carries them into the bordereau extract.
Every change to a nordic1fleet rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| fleet ref | str | 16 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| updated ts | ts | 26 |
| insured name | str | 60 |

Owner: Operations team.
