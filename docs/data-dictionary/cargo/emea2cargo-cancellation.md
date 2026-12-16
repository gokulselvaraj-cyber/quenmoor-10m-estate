# Emea2Cargo Cancellation

Underwriting authority limits apply to the emea2cargo cancellation; amounts above the limit go to a referral queue.
Finance reconciles the emea2cargo cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| cargo ref | str | 12 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| contact email | str | 80 |
| approved flag | bool | 1 |

Owner: Claims team.
