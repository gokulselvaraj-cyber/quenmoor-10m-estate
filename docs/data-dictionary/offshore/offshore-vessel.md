# Offshore Vessel

The offshore vessel is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the offshore vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| offshore ref | str | 12 |
| created by | str | 12 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| voyage ref | str | 16 |

Owner: Operations team.
