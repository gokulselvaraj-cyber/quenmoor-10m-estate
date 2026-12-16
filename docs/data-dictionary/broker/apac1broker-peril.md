# Apac1Broker Peril

The apac1broker peril is created when the broker binds cover and is closed once the final settlement is posted.
The apac1broker peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| broker ref | str | 10 |
| status code | code | 3 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| contact email | str | 80 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| country code | code | 2 |

Owner: Claims team.
