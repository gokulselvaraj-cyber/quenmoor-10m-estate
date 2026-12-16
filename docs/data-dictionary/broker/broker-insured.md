# Broker Insured

Underwriting authority limits apply to the broker insured; amounts above the limit go to a referral queue.
The broker insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| broker ref | str | 12 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| created by | str | 12 |
| contact email | str | 80 |
| country code | code | 2 |
| insured name | str | 60 |

Owner: Finance team.
