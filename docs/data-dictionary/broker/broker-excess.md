# Broker Excess

The broker excess is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the broker excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| broker ref | str | 16 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
