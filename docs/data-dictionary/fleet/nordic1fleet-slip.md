# Nordic1Fleet Slip

The nightly batch picks up open nordic1fleet slip records and carries them into the bordereau extract.
Every change to a nordic1fleet slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| fleet ref | str | 10 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| created ts | ts | 26 |
| container count | int | 5 |
| gross weight kg | dec | 11 |

Owner: Operations team.
