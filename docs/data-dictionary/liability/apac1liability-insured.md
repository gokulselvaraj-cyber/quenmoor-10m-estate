# Apac1Liability Insured

Underwriting authority limits apply to the apac1liability insured; amounts above the limit go to a referral queue.
The apac1liability insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| liability ref | str | 10 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| created by | str | 12 |

Owner: Operations team.
