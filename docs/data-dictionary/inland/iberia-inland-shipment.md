# Iberia Inland Shipment

The iberia inland shipment is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia inland shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| inland ref | str | 16 |
| gross amount | dec | 15 |
| line count | int | 5 |
| port of loading | str | 5 |
| remarks | str | 120 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| container count | int | 5 |
| priority | int | 3 |

Owner: Finance team.
