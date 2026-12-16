# Emea1Project Allocation

Underwriting authority limits apply to the emea1project allocation; amounts above the limit go to a referral queue.
The emea1project allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| project ref | str | 16 |
| currency code | code | 3 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |

Owner: Finance team.
