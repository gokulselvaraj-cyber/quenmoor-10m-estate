# Baltic1Reinsurance Deductible

Every change to a baltic1reinsurance deductible is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1reinsurance deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| reinsurance ref | str | 16 |
| currency code | code | 3 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| expiry date | date | 8 |
| insured name | str | 60 |

Owner: Operations team.
