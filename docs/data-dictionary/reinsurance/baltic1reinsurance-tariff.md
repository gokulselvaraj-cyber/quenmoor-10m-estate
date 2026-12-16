# Baltic1Reinsurance Tariff

The baltic1reinsurance tariff is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1reinsurance tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| reinsurance ref | str | 12 |
| country code | code | 2 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| insured name | str | 60 |

Owner: Underwriting team.
