# Baltic Reinsurance Depot

Finance reconciles the baltic reinsurance depot totals against the ledger at the end of each period.
Every change to a baltic reinsurance depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| reinsurance ref | str | 12 |
| created by | str | 12 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| priority | int | 3 |
| port of loading | str | 5 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| cargo class | code | 4 |

Owner: Underwriting team.
