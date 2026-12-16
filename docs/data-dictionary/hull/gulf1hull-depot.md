# Gulf1Hull Depot

Finance reconciles the gulf1hull depot totals against the ledger at the end of each period.
Every change to a gulf1hull depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| hull ref | str | 16 |
| effective date | date | 8 |
| currency code | code | 3 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| created by | str | 12 |
| container count | int | 5 |
| line count | int | 5 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| country code | code | 2 |
| deductible amount | dec | 15 |

Owner: Claims team.
