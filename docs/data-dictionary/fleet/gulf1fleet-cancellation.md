# Gulf1Fleet Cancellation

Underwriting authority limits apply to the gulf1fleet cancellation; amounts above the limit go to a referral queue.
Finance reconciles the gulf1fleet cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| fleet ref | str | 16 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| port of loading | str | 5 |
| country code | code | 2 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| contact email | str | 80 |

Owner: Claims team.
