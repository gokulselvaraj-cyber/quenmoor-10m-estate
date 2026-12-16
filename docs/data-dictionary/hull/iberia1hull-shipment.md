# Iberia1Hull Shipment

The iberia1hull shipment is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1hull shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| hull ref | str | 10 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| remarks | str | 120 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |

Owner: Claims team.
