# Nordic1Project Rate

Finance reconciles the nordic1project rate totals against the ledger at the end of each period.
Every change to a nordic1project rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| project ref | str | 12 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| treaty ref | str | 12 |

Owner: Operations team.
