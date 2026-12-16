# Amer Cargo Instalment

The amer cargo instalment is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer cargo instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| cargo ref | str | 12 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| contact email | str | 80 |
| currency code | code | 3 |
| container count | int | 5 |
| net amount | dec | 15 |

Owner: Underwriting team.
