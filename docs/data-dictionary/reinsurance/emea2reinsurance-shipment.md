# Emea2Reinsurance Shipment

Underwriting authority limits apply to the emea2reinsurance shipment; amounts above the limit go to a referral queue.
The emea2reinsurance shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| reinsurance ref | str | 10 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| status code | code | 3 |
| line count | int | 5 |
| peril code | code | 4 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| net amount | dec | 15 |

Owner: Claims team.
