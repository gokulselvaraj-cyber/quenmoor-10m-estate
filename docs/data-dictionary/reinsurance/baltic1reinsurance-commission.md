# Baltic1Reinsurance Commission

Every change to a baltic1reinsurance commission is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1reinsurance commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| reinsurance ref | str | 12 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| container count | int | 5 |
| vessel name | str | 40 |
| priority | int | 3 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
