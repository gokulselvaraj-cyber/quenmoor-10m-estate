# Gulf1Broker Peril

Finance reconciles the gulf1broker peril totals against the ledger at the end of each period.
The gulf1broker peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| broker ref | str | 12 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
