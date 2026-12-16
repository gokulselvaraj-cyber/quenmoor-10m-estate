# Iberia Broker Renewal

The iberia broker renewal is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia broker renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| broker ref | str | 10 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| priority | int | 3 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Underwriting team.
