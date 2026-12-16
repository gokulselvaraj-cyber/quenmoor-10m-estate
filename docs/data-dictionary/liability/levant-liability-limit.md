# Levant Liability Limit

Underwriting authority limits apply to the levant liability limit; amounts above the limit go to a referral queue.
The nightly batch picks up open levant liability limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| liability ref | str | 10 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| country code | code | 2 |
| priority | int | 3 |
| currency code | code | 3 |

Owner: Underwriting team.
