# Baltic Fleet Clause

Underwriting authority limits apply to the baltic fleet clause; amounts above the limit go to a referral queue.
Finance reconciles the baltic fleet clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| fleet ref | str | 12 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| container count | int | 5 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| expiry date | date | 8 |

Owner: Reinsurance team.
