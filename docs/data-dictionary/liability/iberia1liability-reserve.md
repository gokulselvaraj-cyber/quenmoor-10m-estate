# Iberia1Liability Reserve

Underwriting authority limits apply to the iberia1liability reserve; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1liability reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| liability ref | str | 10 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| remarks | str | 120 |
| vessel name | str | 40 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| country code | code | 2 |

Owner: Operations team.
