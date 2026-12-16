# Nordic Broker Allocation

The nordic broker allocation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic broker allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| broker ref | str | 16 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| created ts | ts | 26 |

Owner: Claims team.
