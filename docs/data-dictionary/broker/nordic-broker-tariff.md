# Nordic Broker Tariff

Underwriting authority limits apply to the nordic broker tariff; amounts above the limit go to a referral queue.
Finance reconciles the nordic broker tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| broker ref | str | 12 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| container count | int | 5 |
| status code | code | 3 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Operations team.
