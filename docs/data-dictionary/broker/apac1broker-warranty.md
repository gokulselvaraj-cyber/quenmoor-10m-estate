# Apac1Broker Warranty

Underwriting authority limits apply to the apac1broker warranty; amounts above the limit go to a referral queue.
Finance reconciles the apac1broker warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| broker ref | str | 12 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| container count | int | 5 |
| treaty ref | str | 12 |

Owner: Underwriting team.
