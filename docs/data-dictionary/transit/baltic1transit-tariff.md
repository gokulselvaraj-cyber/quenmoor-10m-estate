# Baltic1Transit Tariff

The baltic1transit tariff is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1transit tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| transit ref | str | 16 |
| line count | int | 5 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| container count | int | 5 |
| created ts | ts | 26 |
| port of loading | str | 5 |

Owner: Underwriting team.
