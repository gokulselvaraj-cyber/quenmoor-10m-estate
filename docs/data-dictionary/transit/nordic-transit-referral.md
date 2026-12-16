# Nordic Transit Referral

The nordic transit referral is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic transit referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| transit ref | str | 12 |
| net amount | dec | 15 |
| priority | int | 3 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| contact email | str | 80 |
| port of loading | str | 5 |
| insured name | str | 60 |
| currency code | code | 3 |

Owner: Claims team.
