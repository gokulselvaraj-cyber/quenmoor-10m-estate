# Amer Broker Voyage

Underwriting authority limits apply to the amer broker voyage; amounts above the limit go to a referral queue.
The amer broker voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| broker ref | str | 12 |
| status code | code | 3 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| remarks | str | 120 |
| port of loading | str | 5 |
| effective date | date | 8 |

Owner: Operations team.
