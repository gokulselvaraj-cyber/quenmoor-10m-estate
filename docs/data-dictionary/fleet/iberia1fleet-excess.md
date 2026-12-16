# Iberia1Fleet Excess

Every change to a iberia1fleet excess is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1fleet excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| fleet ref | str | 12 |
| line count | int | 5 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| container count | int | 5 |
| created ts | ts | 26 |
| contact email | str | 80 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
