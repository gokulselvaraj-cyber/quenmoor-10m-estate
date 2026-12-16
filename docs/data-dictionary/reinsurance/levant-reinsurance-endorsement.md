# Levant Reinsurance Endorsement

The levant reinsurance endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant reinsurance endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| reinsurance ref | str | 10 |
| line count | int | 5 |
| port of loading | str | 5 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| currency code | code | 3 |
| container count | int | 5 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| created by | str | 12 |
| priority | int | 3 |

Owner: Underwriting team.
