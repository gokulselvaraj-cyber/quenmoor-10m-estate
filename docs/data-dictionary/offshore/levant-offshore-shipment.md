# Levant Offshore Shipment

Underwriting authority limits apply to the levant offshore shipment; amounts above the limit go to a referral queue.
Finance reconciles the levant offshore shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| offshore ref | str | 12 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |

Owner: Finance team.
