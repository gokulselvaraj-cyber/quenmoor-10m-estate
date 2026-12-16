# Nordic1Cargo Shipment

Underwriting authority limits apply to the nordic1cargo shipment; amounts above the limit go to a referral queue.
Finance reconciles the nordic1cargo shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| cargo ref | str | 10 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| line count | int | 5 |
| expiry date | date | 8 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
