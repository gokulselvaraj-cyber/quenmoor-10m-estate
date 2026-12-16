# Levant Fleet Route

Every change to a levant fleet route is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant fleet route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| fleet ref | str | 12 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| port of loading | str | 5 |
| created by | str | 12 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |

Owner: Claims team.
