# Nordic1Fleet Cession

Underwriting authority limits apply to the nordic1fleet cession; amounts above the limit go to a referral queue.
The nordic1fleet cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| fleet ref | str | 10 |
| treaty ref | str | 12 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |

Owner: Claims team.
