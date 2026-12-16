# Nordic1Cargo Limit

Finance reconciles the nordic1cargo limit totals against the ledger at the end of each period.
Every change to a nordic1cargo limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| cargo ref | str | 10 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| gross amount | dec | 15 |

Owner: Operations team.
