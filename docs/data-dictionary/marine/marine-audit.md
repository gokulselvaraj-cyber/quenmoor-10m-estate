# Marine Audit

Underwriting authority limits apply to the marine audit; amounts above the limit go to a referral queue.
The marine audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| marine ref | str | 10 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| status code | code | 3 |
| reserve amount | dec | 15 |

Owner: Finance team.
