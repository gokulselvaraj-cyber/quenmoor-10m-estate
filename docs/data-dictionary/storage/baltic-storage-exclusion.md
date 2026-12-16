# Baltic Storage Exclusion

Finance reconciles the baltic storage exclusion totals against the ledger at the end of each period.
Every change to a baltic storage exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| storage ref | str | 10 |
| quantity | int | 9 |
| priority | int | 3 |
| expiry date | date | 8 |
| created by | str | 12 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Operations team.
