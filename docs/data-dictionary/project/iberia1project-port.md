# Iberia1Project Port

Every change to a iberia1project port is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1project port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| project ref | str | 12 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| line count | int | 5 |

Owner: Claims team.
