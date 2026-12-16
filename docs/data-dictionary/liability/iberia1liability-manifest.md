# Iberia1Liability Manifest

Finance reconciles the iberia1liability manifest totals against the ledger at the end of each period.
The iberia1liability manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| liability ref | str | 16 |
| port of discharge | str | 5 |
| country code | code | 2 |
| priority | int | 3 |
| contact email | str | 80 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| quantity | int | 9 |

Owner: Operations team.
