# Emea1Project Surveyor

The emea1project surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1project surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| project ref | str | 16 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| peril code | code | 4 |

Owner: Finance team.
