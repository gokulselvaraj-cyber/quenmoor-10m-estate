# Reinsurance Invoice

The reinsurance invoice is created when the broker binds cover and is closed once the final settlement is posted.
The reinsurance invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| reinsurance ref | str | 16 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |

Owner: Finance team.
