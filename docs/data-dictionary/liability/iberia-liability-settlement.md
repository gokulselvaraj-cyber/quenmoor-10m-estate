# Iberia Liability Settlement

The nightly batch picks up open iberia liability settlement records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia liability settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| liability ref | str | 10 |
| remarks | str | 120 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |

Owner: Operations team.
