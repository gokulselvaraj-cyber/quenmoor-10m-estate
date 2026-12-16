# Baltic1Inland Condition

Every change to a baltic1inland condition is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1inland condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| inland ref | str | 12 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| created by | str | 12 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| currency code | code | 3 |

Owner: Claims team.
