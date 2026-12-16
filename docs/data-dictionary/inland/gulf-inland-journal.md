# Gulf Inland Journal

Underwriting authority limits apply to the gulf inland journal; amounts above the limit go to a referral queue.
The gulf inland journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| inland ref | str | 12 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| container count | int | 5 |
| created by | str | 12 |
| effective date | date | 8 |
| contact email | str | 80 |
| status code | code | 3 |
| line count | int | 5 |

Owner: Claims team.
