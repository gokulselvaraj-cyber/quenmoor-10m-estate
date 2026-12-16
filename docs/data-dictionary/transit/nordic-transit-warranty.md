# Nordic Transit Warranty

Underwriting authority limits apply to the nordic transit warranty; amounts above the limit go to a referral queue.
The nordic transit warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| transit ref | str | 10 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| status code | code | 3 |
| priority | int | 3 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| approved flag | bool | 1 |

Owner: Finance team.
