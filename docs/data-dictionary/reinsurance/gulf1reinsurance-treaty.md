# Gulf1Reinsurance Treaty

The gulf1reinsurance treaty is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1reinsurance treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| reinsurance ref | str | 12 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| status code | code | 3 |

Owner: Underwriting team.
