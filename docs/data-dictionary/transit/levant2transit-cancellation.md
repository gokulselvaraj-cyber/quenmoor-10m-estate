# Levant2Transit Cancellation

The levant2transit cancellation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2transit cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| transit ref | str | 16 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| peril code | code | 4 |
| created by | str | 12 |
| net amount | dec | 15 |
| quantity | int | 9 |
| deductible amount | dec | 15 |

Owner: Claims team.
