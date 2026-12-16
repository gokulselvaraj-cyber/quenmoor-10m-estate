# Iberia1Fleet Treaty

Every change to a iberia1fleet treaty is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1fleet treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| fleet ref | str | 16 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| container count | int | 5 |

Owner: Operations team.
