# Gulf Reinsurance Lineslip

Underwriting authority limits apply to the gulf reinsurance lineslip; amounts above the limit go to a referral queue.
The gulf reinsurance lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| reinsurance ref | str | 16 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| settlement date | date | 8 |
| currency code | code | 3 |
| status code | code | 3 |
| quantity | int | 9 |
| remarks | str | 120 |

Owner: Reinsurance team.
