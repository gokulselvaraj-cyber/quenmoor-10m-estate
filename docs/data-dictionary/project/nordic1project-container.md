# Nordic1Project Container

Finance reconciles the nordic1project container totals against the ledger at the end of each period.
Every change to a nordic1project container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| project ref | str | 10 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| country code | code | 2 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| priority | int | 3 |

Owner: Operations team.
