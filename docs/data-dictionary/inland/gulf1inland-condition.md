# Gulf1Inland Condition

Every change to a gulf1inland condition is written to the audit table with the user id and a timestamp.
Every change to a gulf1inland condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| inland ref | str | 10 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| effective date | date | 8 |

Owner: Operations team.
