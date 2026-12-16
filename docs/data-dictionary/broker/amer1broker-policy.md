# Amer1Broker Policy

Underwriting authority limits apply to the amer1broker policy; amounts above the limit go to a referral queue.
The amer1broker policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| broker ref | str | 10 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| quantity | int | 9 |
| remarks | str | 120 |
| vessel name | str | 40 |
| country code | code | 2 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |

Owner: Claims team.
