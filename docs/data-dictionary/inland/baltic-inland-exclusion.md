# Baltic Inland Exclusion

The baltic inland exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic inland exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| inland ref | str | 12 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| peril code | code | 4 |
| created by | str | 12 |

Owner: Claims team.
