# Baltic Storage Bordereau

Every change to a baltic storage bordereau is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic storage bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| storage ref | str | 10 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |

Owner: Claims team.
