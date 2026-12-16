# Nordic1Cargo Voyage

Underwriting authority limits apply to the nordic1cargo voyage; amounts above the limit go to a referral queue.
Finance reconciles the nordic1cargo voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| cargo ref | str | 16 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| peril code | code | 4 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |

Owner: Operations team.
