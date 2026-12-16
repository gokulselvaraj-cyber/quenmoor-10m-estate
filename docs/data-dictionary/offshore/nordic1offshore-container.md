# Nordic1Offshore Container

The nordic1offshore container is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1offshore container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| offshore ref | str | 10 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| created by | str | 12 |
| settlement date | date | 8 |

Owner: Underwriting team.
