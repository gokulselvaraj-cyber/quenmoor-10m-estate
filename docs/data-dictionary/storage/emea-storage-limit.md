# Emea Storage Limit

The emea storage limit is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea storage limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| storage ref | str | 10 |
| expiry date | date | 8 |
| currency code | code | 3 |
| line count | int | 5 |
| remarks | str | 120 |
| contact email | str | 80 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| container count | int | 5 |

Owner: Operations team.
