# Emea Marine Carrier

The emea marine carrier is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea marine carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| marine ref | str | 10 |
| container count | int | 5 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |

Owner: Operations team.
