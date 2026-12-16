# Nordic1Liability Retrocession

Underwriting authority limits apply to the nordic1liability retrocession; amounts above the limit go to a referral queue.
The nordic1liability retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| liability ref | str | 12 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| quantity | int | 9 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Finance team.
