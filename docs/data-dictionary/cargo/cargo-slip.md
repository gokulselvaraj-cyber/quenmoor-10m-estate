# Cargo Slip

Underwriting authority limits apply to the cargo slip; amounts above the limit go to a referral queue.
The nightly batch picks up open cargo slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| cargo ref | str | 12 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| expiry date | date | 8 |

Owner: Reinsurance team.
