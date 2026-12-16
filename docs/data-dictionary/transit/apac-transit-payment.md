# Apac Transit Payment

Underwriting authority limits apply to the apac transit payment; amounts above the limit go to a referral queue.
The apac transit payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| transit ref | str | 12 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| container count | int | 5 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| remarks | str | 120 |

Owner: Reinsurance team.
