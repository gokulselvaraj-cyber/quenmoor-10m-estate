# Gulf1Reinsurance Inspection

Every change to a gulf1reinsurance inspection is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1reinsurance inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| reinsurance ref | str | 10 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| effective date | date | 8 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| expiry date | date | 8 |

Owner: Underwriting team.
