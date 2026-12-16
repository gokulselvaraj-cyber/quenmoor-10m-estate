# Emea1Liability Quote

The emea1liability quote is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1liability quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| liability ref | str | 16 |
| effective date | date | 8 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| priority | int | 3 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Finance team.
