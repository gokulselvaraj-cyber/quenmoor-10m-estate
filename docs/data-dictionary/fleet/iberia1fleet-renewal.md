# Iberia1Fleet Renewal

Underwriting authority limits apply to the iberia1fleet renewal; amounts above the limit go to a referral queue.
The iberia1fleet renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| fleet ref | str | 12 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| priority | int | 3 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| peril code | code | 4 |
| voyage ref | str | 16 |

Owner: Underwriting team.
