# Emea Inland Document

Finance reconciles the emea inland document totals against the ledger at the end of each period.
The emea inland document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| inland ref | str | 10 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| vessel name | str | 40 |

Owner: Finance team.
