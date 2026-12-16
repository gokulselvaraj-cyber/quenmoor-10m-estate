# Fleet Audit

Underwriting authority limits apply to the fleet audit; amounts above the limit go to a referral queue.
The fleet audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| fleet ref | str | 12 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| country code | code | 2 |
| currency code | code | 3 |

Owner: Operations team.
