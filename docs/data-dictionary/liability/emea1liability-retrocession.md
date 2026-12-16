# Emea1Liability Retrocession

The emea1liability retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1liability retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| liability ref | str | 10 |
| insured name | str | 60 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| created by | str | 12 |
| port of loading | str | 5 |
| line count | int | 5 |
| settlement date | date | 8 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| status code | code | 3 |

Owner: Finance team.
