# Iberia Broker Shipment

Every change to a iberia broker shipment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia broker shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| broker ref | str | 10 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| status code | code | 3 |
| port of loading | str | 5 |
| country code | code | 2 |
| container count | int | 5 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| effective date | date | 8 |

Owner: Claims team.
