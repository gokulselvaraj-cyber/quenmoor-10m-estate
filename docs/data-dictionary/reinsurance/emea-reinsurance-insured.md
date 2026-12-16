# Emea Reinsurance Insured

The emea reinsurance insured is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea reinsurance insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| reinsurance ref | str | 10 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| line count | int | 5 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Underwriting team.
