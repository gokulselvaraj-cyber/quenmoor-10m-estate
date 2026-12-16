# Amer Transit Endorsement

Every change to a amer transit endorsement is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer transit endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| transit ref | str | 10 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| line count | int | 5 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| insured name | str | 60 |

Owner: Claims team.
