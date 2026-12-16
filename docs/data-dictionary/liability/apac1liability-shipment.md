# Apac1Liability Shipment

Underwriting authority limits apply to the apac1liability shipment; amounts above the limit go to a referral queue.
Every change to a apac1liability shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| liability ref | str | 10 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| container count | int | 5 |
| expiry date | date | 8 |
| insured name | str | 60 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| country code | code | 2 |

Owner: Underwriting team.
