# Emea2Marine Lineslip

The emea2marine lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2marine lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| marine ref | str | 12 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| insured name | str | 60 |
| port of loading | str | 5 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |

Owner: Claims team.
