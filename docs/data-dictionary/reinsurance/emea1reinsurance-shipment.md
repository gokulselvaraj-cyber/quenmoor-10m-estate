# Emea1Reinsurance Shipment

Finance reconciles the emea1reinsurance shipment totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1reinsurance shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| reinsurance ref | str | 16 |
| created by | str | 12 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| currency code | code | 3 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| peril code | code | 4 |

Owner: Finance team.
