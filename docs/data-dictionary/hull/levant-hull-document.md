# Levant Hull Document

Underwriting authority limits apply to the levant hull document; amounts above the limit go to a referral queue.
The levant hull document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| hull ref | str | 10 |
| cargo class | code | 4 |
| status code | code | 3 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| priority | int | 3 |
| sum insured | dec | 15 |
| created by | str | 12 |
| contact email | str | 80 |
| insured name | str | 60 |

Owner: Finance team.
