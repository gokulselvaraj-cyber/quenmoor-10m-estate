# Emea1Broker Lineslip

The nightly batch picks up open emea1broker lineslip records and carries them into the bordereau extract.
The emea1broker lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| broker ref | str | 12 |
| vessel name | str | 40 |
| peril code | code | 4 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| port of loading | str | 5 |

Owner: Reinsurance team.
