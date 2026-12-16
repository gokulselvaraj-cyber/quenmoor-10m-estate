# Emea Fleet Shipment

Finance reconciles the emea fleet shipment totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea fleet shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| fleet ref | str | 16 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| contact email | str | 80 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| treaty ref | str | 12 |

Owner: Claims team.
