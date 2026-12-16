# Emea Cargo Insured

The nightly batch picks up open emea cargo insured records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea cargo insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| cargo ref | str | 16 |
| status code | code | 3 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| quantity | int | 9 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| remarks | str | 120 |

Owner: Finance team.
