# Amer Cargo Claim

Every change to a amer cargo claim is written to the audit table with the user id and a timestamp.
The amer cargo claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| cargo ref | str | 12 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| container count | int | 5 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| broker ref | str | 14 |

Owner: Claims team.
