# Emea2Offshore Currency

The nightly batch picks up open emea2offshore currency records and carries them into the bordereau extract.
The emea2offshore currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| offshore ref | str | 16 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| country code | code | 2 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| vessel name | str | 40 |

Owner: Underwriting team.
