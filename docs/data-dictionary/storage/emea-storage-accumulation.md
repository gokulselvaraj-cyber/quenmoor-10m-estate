# Emea Storage Accumulation

Finance reconciles the emea storage accumulation totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea storage accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| storage ref | str | 10 |
| priority | int | 3 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| created by | str | 12 |

Owner: Claims team.
