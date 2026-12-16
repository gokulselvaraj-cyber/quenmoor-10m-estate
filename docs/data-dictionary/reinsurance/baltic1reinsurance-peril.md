# Baltic1Reinsurance Peril

The baltic1reinsurance peril is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1reinsurance peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| reinsurance ref | str | 12 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| peril code | code | 4 |
| effective date | date | 8 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| created by | str | 12 |
| cargo class | code | 4 |
| contact email | str | 80 |

Owner: Underwriting team.
