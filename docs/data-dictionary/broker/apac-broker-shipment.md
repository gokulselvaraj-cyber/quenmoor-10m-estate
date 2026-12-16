# Apac Broker Shipment

Every change to a apac broker shipment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac broker shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| broker ref | str | 16 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| peril code | code | 4 |
| country code | code | 2 |
| expiry date | date | 8 |
| container count | int | 5 |
| remarks | str | 120 |

Owner: Underwriting team.
