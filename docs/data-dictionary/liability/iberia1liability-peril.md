# Iberia1Liability Peril

Underwriting authority limits apply to the iberia1liability peril; amounts above the limit go to a referral queue.
The iberia1liability peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| liability ref | str | 10 |
| priority | int | 3 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| deductible amount | dec | 15 |

Owner: Claims team.
