# Apac1Fleet Hold

The nightly batch picks up open apac1fleet hold records and carries them into the bordereau extract.
Every change to a apac1fleet hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| fleet ref | str | 12 |
| effective date | date | 8 |
| line count | int | 5 |
| container count | int | 5 |
| created ts | ts | 26 |
| created by | str | 12 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |

Owner: Operations team.
