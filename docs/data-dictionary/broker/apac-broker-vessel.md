# Apac Broker Vessel

The apac broker vessel is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac broker vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| broker ref | str | 16 |
| status code | code | 3 |
| insured name | str | 60 |
| container count | int | 5 |
| priority | int | 3 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Finance team.
