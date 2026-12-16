# Emea Storage Lineslip

The emea storage lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea storage lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| storage ref | str | 12 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| insured name | str | 60 |
| container count | int | 5 |
| expiry date | date | 8 |
| remarks | str | 120 |
| line count | int | 5 |

Owner: Underwriting team.
