# Emea1Fleet Cancellation

Finance reconciles the emea1fleet cancellation totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1fleet cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| fleet ref | str | 10 |
| port of discharge | str | 5 |
| country code | code | 2 |
| contact email | str | 80 |
| created by | str | 12 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| expiry date | date | 8 |

Owner: Finance team.
