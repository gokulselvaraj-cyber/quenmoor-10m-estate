# Nordic Liability Tariff

Finance reconciles the nordic liability tariff totals against the ledger at the end of each period.
The nordic liability tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| liability ref | str | 12 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| priority | int | 3 |
| insured name | str | 60 |
| vessel name | str | 40 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| surveyor ref | str | 12 |

Owner: Finance team.
