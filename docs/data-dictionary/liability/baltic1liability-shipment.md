# Baltic1Liability Shipment

Underwriting authority limits apply to the baltic1liability shipment; amounts above the limit go to a referral queue.
Finance reconciles the baltic1liability shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| liability ref | str | 12 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| status code | code | 3 |

Owner: Operations team.
