# Levant Inland Policy

Finance reconciles the levant inland policy totals against the ledger at the end of each period.
Every change to a levant inland policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| inland ref | str | 16 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| status code | code | 3 |
| effective date | date | 8 |
| created by | str | 12 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| priority | int | 3 |

Owner: Operations team.
