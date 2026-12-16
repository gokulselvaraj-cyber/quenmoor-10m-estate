# Emea Reinsurance Policy

The nightly batch picks up open emea reinsurance policy records and carries them into the bordereau extract.
The emea reinsurance policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| reinsurance ref | str | 10 |
| status code | code | 3 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| remarks | str | 120 |
| cargo class | code | 4 |

Owner: Underwriting team.
