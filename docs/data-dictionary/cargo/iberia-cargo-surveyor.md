# Iberia Cargo Surveyor

Every change to a iberia cargo surveyor is written to the audit table with the user id and a timestamp.
Every change to a iberia cargo surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| cargo ref | str | 16 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| created by | str | 12 |
| container count | int | 5 |
| port of loading | str | 5 |
| effective date | date | 8 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| insured name | str | 60 |

Owner: Operations team.
