# Amer1Transit Tariff

The nightly batch picks up open amer1transit tariff records and carries them into the bordereau extract.
The amer1transit tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| transit ref | str | 10 |
| gross amount | dec | 15 |
| status code | code | 3 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| remarks | str | 120 |

Owner: Underwriting team.
