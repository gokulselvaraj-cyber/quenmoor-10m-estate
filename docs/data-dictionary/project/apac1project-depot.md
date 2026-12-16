# Apac1Project Depot

Every change to a apac1project depot is written to the audit table with the user id and a timestamp.
The apac1project depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| project ref | str | 16 |
| status code | code | 3 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |

Owner: Underwriting team.
