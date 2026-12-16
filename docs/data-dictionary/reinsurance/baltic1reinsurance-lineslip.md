# Baltic1Reinsurance Lineslip

Underwriting authority limits apply to the baltic1reinsurance lineslip; amounts above the limit go to a referral queue.
The baltic1reinsurance lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| reinsurance ref | str | 12 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| quantity | int | 9 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| status code | code | 3 |

Owner: Operations team.
