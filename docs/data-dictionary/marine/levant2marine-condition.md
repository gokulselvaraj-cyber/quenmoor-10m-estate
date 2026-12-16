# Levant2Marine Condition

Every change to a levant2marine condition is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2marine condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| marine ref | str | 10 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| container count | int | 5 |
| country code | code | 2 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| vessel name | str | 40 |

Owner: Finance team.
