# Iberia Storage Endorsement

Every change to a iberia storage endorsement is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia storage endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| storage ref | str | 10 |
| port of discharge | str | 5 |
| created by | str | 12 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| effective date | date | 8 |
| priority | int | 3 |
| expiry date | date | 8 |

Owner: Claims team.
