# Nordic1Broker Exposure

Finance reconciles the nordic1broker exposure totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1broker exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| broker ref | str | 16 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| container count | int | 5 |
| created ts | ts | 26 |
| insured name | str | 60 |
| cargo class | code | 4 |

Owner: Finance team.
