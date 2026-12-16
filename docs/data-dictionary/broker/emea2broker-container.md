# Emea2Broker Container

The emea2broker container is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2broker container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| broker ref | str | 10 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| insured name | str | 60 |

Owner: Operations team.
