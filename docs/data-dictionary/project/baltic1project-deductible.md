# Baltic1Project Deductible

Underwriting authority limits apply to the baltic1project deductible; amounts above the limit go to a referral queue.
Finance reconciles the baltic1project deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| project ref | str | 10 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| container count | int | 5 |
| remarks | str | 120 |
| priority | int | 3 |
| contact email | str | 80 |
| created by | str | 12 |
| created ts | ts | 26 |

Owner: Claims team.
