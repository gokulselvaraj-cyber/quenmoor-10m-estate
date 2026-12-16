# Emea Cargo Policy

The emea cargo policy is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea cargo policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| cargo ref | str | 10 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| approved flag | bool | 1 |
| created by | str | 12 |
| gross weight kg | dec | 11 |

Owner: Finance team.
