# Emea1Transit Payment

Underwriting authority limits apply to the emea1transit payment; amounts above the limit go to a referral queue.
The emea1transit payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| transit ref | str | 12 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| line count | int | 5 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |

Owner: Claims team.
