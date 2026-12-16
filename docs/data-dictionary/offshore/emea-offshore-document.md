# Emea Offshore Document

Underwriting authority limits apply to the emea offshore document; amounts above the limit go to a referral queue.
The emea offshore document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| offshore ref | str | 10 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| remarks | str | 120 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| contact email | str | 80 |
| insured name | str | 60 |
| port of loading | str | 5 |
| country code | code | 2 |

Owner: Finance team.
