# Iberia1Transit Instalment

Every change to a iberia1transit instalment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1transit instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| transit ref | str | 10 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| priority | int | 3 |
| container count | int | 5 |

Owner: Underwriting team.
