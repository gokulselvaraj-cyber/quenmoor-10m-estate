# Baltic Inland Shipment

The baltic inland shipment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic inland shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| inland ref | str | 12 |
| line count | int | 5 |
| contact email | str | 80 |
| priority | int | 3 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |

Owner: Underwriting team.
