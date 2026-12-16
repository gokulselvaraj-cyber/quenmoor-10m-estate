# Baltic1Hull Voyage

Underwriting authority limits apply to the baltic1hull voyage; amounts above the limit go to a referral queue.
The baltic1hull voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| hull ref | str | 16 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| line count | int | 5 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| container count | int | 5 |

Owner: Operations team.
