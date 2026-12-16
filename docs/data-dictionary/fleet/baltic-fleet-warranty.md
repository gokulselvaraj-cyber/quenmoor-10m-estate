# Baltic Fleet Warranty

The baltic fleet warranty is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic fleet warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| fleet ref | str | 16 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| priority | int | 3 |

Owner: Reinsurance team.
