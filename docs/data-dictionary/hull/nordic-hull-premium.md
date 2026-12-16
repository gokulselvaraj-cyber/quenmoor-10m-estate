# Nordic Hull Premium

Underwriting authority limits apply to the nordic hull premium; amounts above the limit go to a referral queue.
The nordic hull premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| hull ref | str | 10 |
| status code | code | 3 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| quantity | int | 9 |
| settlement date | date | 8 |
| currency code | code | 3 |

Owner: Operations team.
