# Amer1Storage Shipment

Underwriting authority limits apply to the amer1storage shipment; amounts above the limit go to a referral queue.
The amer1storage shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| storage ref | str | 10 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| created by | str | 12 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| line count | int | 5 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
