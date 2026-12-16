# Amer Inland Limit

Every change to a amer inland limit is written to the audit table with the user id and a timestamp.
The amer inland limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| inland ref | str | 12 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |

Owner: Underwriting team.
