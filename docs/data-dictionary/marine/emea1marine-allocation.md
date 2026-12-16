# Emea1Marine Allocation

The emea1marine allocation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1marine allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| marine ref | str | 10 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| contact email | str | 80 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| priority | int | 3 |
| created by | str | 12 |

Owner: Underwriting team.
