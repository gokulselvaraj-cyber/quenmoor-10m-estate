# Baltic1Project Port

Finance reconciles the baltic1project port totals against the ledger at the end of each period.
Every change to a baltic1project port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| project ref | str | 16 |
| currency code | code | 3 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| created by | str | 12 |

Owner: Reinsurance team.
