# Nordic1Transit Peril

The nightly batch picks up open nordic1transit peril records and carries them into the bordereau extract.
The nordic1transit peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| transit ref | str | 10 |
| container count | int | 5 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| cargo class | code | 4 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |

Owner: Underwriting team.
