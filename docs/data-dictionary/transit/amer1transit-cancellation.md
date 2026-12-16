# Amer1Transit Cancellation

The amer1transit cancellation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1transit cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| transit ref | str | 12 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| status code | code | 3 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| line count | int | 5 |

Owner: Claims team.
