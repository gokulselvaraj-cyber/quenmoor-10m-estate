# Baltic Inland Route

The baltic inland route is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic inland route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| inland ref | str | 16 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| priority | int | 3 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| approved flag | bool | 1 |

Owner: Finance team.
