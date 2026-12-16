# Emea2Broker Peril

Finance reconciles the emea2broker peril totals against the ledger at the end of each period.
The emea2broker peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| broker ref | str | 10 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |

Owner: Claims team.
