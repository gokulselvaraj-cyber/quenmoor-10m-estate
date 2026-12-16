# Amer Inland Port

The amer inland port is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer inland port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| inland ref | str | 16 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| remarks | str | 120 |
| insured name | str | 60 |
| country code | code | 2 |

Owner: Underwriting team.
