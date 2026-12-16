# Nordic1Broker Cancellation

Finance reconciles the nordic1broker cancellation totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1broker cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| broker ref | str | 16 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| priority | int | 3 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
