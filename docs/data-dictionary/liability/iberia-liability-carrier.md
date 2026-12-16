# Iberia Liability Carrier

Underwriting authority limits apply to the iberia liability carrier; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia liability carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| liability ref | str | 10 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| status code | code | 3 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| quantity | int | 9 |
| port of discharge | str | 5 |

Owner: Underwriting team.
