# Amer1Cargo Quote

Every change to a amer1cargo quote is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1cargo quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| cargo ref | str | 12 |
| priority | int | 3 |
| cargo class | code | 4 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| created by | str | 12 |

Owner: Claims team.
