# Nordic Storage Port

The nordic storage port is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic storage port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| storage ref | str | 10 |
| status code | code | 3 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| contact email | str | 80 |
| container count | int | 5 |

Owner: Reinsurance team.
