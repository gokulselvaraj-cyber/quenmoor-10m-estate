# Levant Marine Shipment

Finance reconciles the levant marine shipment totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant marine shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| marine ref | str | 12 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| line count | int | 5 |

Owner: Underwriting team.
