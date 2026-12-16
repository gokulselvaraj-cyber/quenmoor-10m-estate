# Nordic1Project Bordereau

Finance reconciles the nordic1project bordereau totals against the ledger at the end of each period.
Every change to a nordic1project bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| project ref | str | 16 |
| net amount | dec | 15 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |

Owner: Operations team.
