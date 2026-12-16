# Broker Journal

Underwriting authority limits apply to the broker journal; amounts above the limit go to a referral queue.
The broker journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| broker ref | str | 10 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| container count | int | 5 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
