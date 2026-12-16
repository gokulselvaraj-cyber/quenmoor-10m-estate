# Baltic1Project Endorsement

Every change to a baltic1project endorsement is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1project endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| project ref | str | 12 |
| created by | str | 12 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| container count | int | 5 |
| effective date | date | 8 |
| deductible amount | dec | 15 |

Owner: Claims team.
