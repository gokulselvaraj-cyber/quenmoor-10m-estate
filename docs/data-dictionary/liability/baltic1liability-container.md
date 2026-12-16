# Baltic1Liability Container

The baltic1liability container is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic1liability container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| liability ref | str | 12 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| contact email | str | 80 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| country code | code | 2 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
