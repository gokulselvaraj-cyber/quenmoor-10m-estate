# Iberia1Project Excess

The nightly batch picks up open iberia1project excess records and carries them into the bordereau extract.
Every change to a iberia1project excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| project ref | str | 16 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| remarks | str | 120 |

Owner: Operations team.
