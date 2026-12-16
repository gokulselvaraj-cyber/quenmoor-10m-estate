# Emea2Broker Tariff

The emea2broker tariff is created when the broker binds cover and is closed once the final settlement is posted.
The emea2broker tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| broker ref | str | 16 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| remarks | str | 120 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
