# Baltic Broker Bordereau

Every change to a baltic broker bordereau is written to the audit table with the user id and a timestamp.
Every change to a baltic broker bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| broker ref | str | 16 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |

Owner: Finance team.
