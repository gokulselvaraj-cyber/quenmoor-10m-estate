# Nordic1Project Statement

Every change to a nordic1project statement is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1project statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| project ref | str | 16 |
| contact email | str | 80 |
| status code | code | 3 |
| priority | int | 3 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| container count | int | 5 |
| cargo class | code | 4 |

Owner: Underwriting team.
