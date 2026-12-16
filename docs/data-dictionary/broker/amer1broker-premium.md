# Amer1Broker Premium

The amer1broker premium is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1broker premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| broker ref | str | 16 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| status code | code | 3 |

Owner: Operations team.
