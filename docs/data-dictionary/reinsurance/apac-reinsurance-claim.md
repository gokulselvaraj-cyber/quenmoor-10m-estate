# Apac Reinsurance Claim

The apac reinsurance claim is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac reinsurance claim; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| reinsurance ref | str | 12 |
| container count | int | 5 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| line count | int | 5 |
| status code | code | 3 |
| currency code | code | 3 |
| reserve amount | dec | 15 |

Owner: Operations team.
