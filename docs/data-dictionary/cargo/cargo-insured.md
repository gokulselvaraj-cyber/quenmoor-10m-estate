# Cargo Insured

The nightly batch picks up open cargo insured records and carries them into the bordereau extract.
The nightly batch picks up open cargo insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| cargo ref | str | 16 |
| updated ts | ts | 26 |
| country code | code | 2 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |

Owner: Underwriting team.
