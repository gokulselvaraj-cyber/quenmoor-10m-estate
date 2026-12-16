# Emea Transit Excess

The emea transit excess is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea transit excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| transit ref | str | 10 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| contact email | str | 80 |

Owner: Reinsurance team.
