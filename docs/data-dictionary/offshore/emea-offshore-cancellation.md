# Emea Offshore Cancellation

Underwriting authority limits apply to the emea offshore cancellation; amounts above the limit go to a referral queue.
The emea offshore cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| offshore ref | str | 12 |
| gross amount | dec | 15 |
| line count | int | 5 |
| priority | int | 3 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |

Owner: Underwriting team.
