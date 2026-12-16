# Amer Inland Surveyor

The amer inland surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer inland surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| inland ref | str | 16 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| status code | code | 3 |
| created by | str | 12 |
| contact email | str | 80 |
| peril code | code | 4 |

Owner: Finance team.
