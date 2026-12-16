# Emea2Liability Carrier

The nightly batch picks up open emea2liability carrier records and carries them into the bordereau extract.
The emea2liability carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| liability ref | str | 12 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| container count | int | 5 |
| contact email | str | 80 |
| status code | code | 3 |
| effective date | date | 8 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
