# Emea1Offshore Port

The emea1offshore port is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1offshore port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| offshore ref | str | 10 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| peril code | code | 4 |

Owner: Claims team.
