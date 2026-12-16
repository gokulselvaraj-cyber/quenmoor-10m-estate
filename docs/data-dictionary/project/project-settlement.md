# Project Settlement

Every change to a project settlement is written to the audit table with the user id and a timestamp.
Every change to a project settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| project ref | str | 16 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |

Owner: Operations team.
