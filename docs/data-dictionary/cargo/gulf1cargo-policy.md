# Gulf1Cargo Policy

Finance reconciles the gulf1cargo policy totals against the ledger at the end of each period.
Every change to a gulf1cargo policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| cargo ref | str | 12 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |

Owner: Claims team.
