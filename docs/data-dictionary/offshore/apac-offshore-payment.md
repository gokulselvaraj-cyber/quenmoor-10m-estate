# Apac Offshore Payment

The apac offshore payment is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac offshore payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| offshore ref | str | 12 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| broker ref | str | 14 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| line count | int | 5 |
| lien flag | bool | 1 |
| status code | code | 3 |
| vessel name | str | 40 |

Owner: Reinsurance team.
