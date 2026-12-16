# Gulf Fleet Port

Underwriting authority limits apply to the gulf fleet port; amounts above the limit go to a referral queue.
Finance reconciles the gulf fleet port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| fleet ref | str | 10 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| status code | code | 3 |
| peril code | code | 4 |
| insured name | str | 60 |

Owner: Finance team.
