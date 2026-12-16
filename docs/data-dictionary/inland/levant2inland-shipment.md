# Levant2Inland Shipment

Underwriting authority limits apply to the levant2inland shipment; amounts above the limit go to a referral queue.
Finance reconciles the levant2inland shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| inland ref | str | 12 |
| broker ref | str | 14 |
| priority | int | 3 |
| status code | code | 3 |
| remarks | str | 120 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| container count | int | 5 |
| lien flag | bool | 1 |

Owner: Operations team.
