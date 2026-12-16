# Baltic Inland Policy

Underwriting authority limits apply to the baltic inland policy; amounts above the limit go to a referral queue.
The baltic inland policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| inland ref | str | 12 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| expiry date | date | 8 |

Owner: Operations team.
