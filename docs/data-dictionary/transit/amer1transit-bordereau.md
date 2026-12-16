# Amer1Transit Bordereau

The nightly batch picks up open amer1transit bordereau records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1transit bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| transit ref | str | 12 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| currency code | code | 3 |

Owner: Operations team.
