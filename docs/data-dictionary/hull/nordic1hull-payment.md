# Nordic1Hull Payment

Underwriting authority limits apply to the nordic1hull payment; amounts above the limit go to a referral queue.
The nordic1hull payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| hull ref | str | 12 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| effective date | date | 8 |
| net amount | dec | 15 |

Owner: Underwriting team.
