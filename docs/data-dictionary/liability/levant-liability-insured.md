# Levant Liability Insured

Underwriting authority limits apply to the levant liability insured; amounts above the limit go to a referral queue.
The nightly batch picks up open levant liability insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| liability ref | str | 10 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Underwriting team.
