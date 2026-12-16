# Gulf1Transit Insured

The nightly batch picks up open gulf1transit insured records and carries them into the bordereau extract.
The gulf1transit insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| transit ref | str | 16 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| container count | int | 5 |
| contact email | str | 80 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| line count | int | 5 |

Owner: Reinsurance team.
