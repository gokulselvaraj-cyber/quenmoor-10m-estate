# Gulf Inland Document

Underwriting authority limits apply to the gulf inland document; amounts above the limit go to a referral queue.
The gulf inland document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| inland ref | str | 16 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| rate pct | dec | 7 |

Owner: Operations team.
