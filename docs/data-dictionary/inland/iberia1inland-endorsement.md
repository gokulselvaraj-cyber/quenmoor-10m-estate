# Iberia1Inland Endorsement

Every change to a iberia1inland endorsement is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1inland endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| inland ref | str | 12 |
| currency code | code | 3 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| contact email | str | 80 |

Owner: Claims team.
