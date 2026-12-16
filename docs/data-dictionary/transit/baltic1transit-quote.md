# Baltic1Transit Quote

Finance reconciles the baltic1transit quote totals against the ledger at the end of each period.
Every change to a baltic1transit quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| transit ref | str | 12 |
| port of loading | str | 5 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| container count | int | 5 |
| contact email | str | 80 |

Owner: Reinsurance team.
