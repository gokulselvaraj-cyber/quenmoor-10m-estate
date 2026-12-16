# Gulf1Fleet Claim

Underwriting authority limits apply to the gulf1fleet claim; amounts above the limit go to a referral queue.
The gulf1fleet claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| fleet ref | str | 10 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |

Owner: Reinsurance team.
