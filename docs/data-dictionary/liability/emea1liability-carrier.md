# Emea1Liability Carrier

Finance reconciles the emea1liability carrier totals against the ledger at the end of each period.
The nightly batch picks up open emea1liability carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| liability ref | str | 12 |
| created by | str | 12 |
| country code | code | 2 |
| insured name | str | 60 |
| currency code | code | 3 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| expiry date | date | 8 |

Owner: Underwriting team.
