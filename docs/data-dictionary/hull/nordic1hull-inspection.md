# Nordic1Hull Inspection

Every change to a nordic1hull inspection is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1hull inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| hull ref | str | 12 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| effective date | date | 8 |

Owner: Underwriting team.
