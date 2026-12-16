# Nordic1Transit Endorsement

Finance reconciles the nordic1transit endorsement totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1transit endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| transit ref | str | 12 |
| priority | int | 3 |
| currency code | code | 3 |
| created ts | ts | 26 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| status code | code | 3 |

Owner: Finance team.
