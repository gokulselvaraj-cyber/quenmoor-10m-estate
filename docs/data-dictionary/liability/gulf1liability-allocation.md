# Gulf1Liability Allocation

The gulf1liability allocation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1liability allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| liability ref | str | 10 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| remarks | str | 120 |
| insured name | str | 60 |

Owner: Reinsurance team.
