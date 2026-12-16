# Iberia Marine Deductible

The iberia marine deductible is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia marine deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| marine ref | str | 12 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| vessel name | str | 40 |

Owner: Finance team.
