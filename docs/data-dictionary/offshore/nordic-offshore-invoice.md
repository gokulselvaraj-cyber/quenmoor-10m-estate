# Nordic Offshore Invoice

Finance reconciles the nordic offshore invoice totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic offshore invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| offshore ref | str | 10 |
| country code | code | 2 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| container count | int | 5 |
| priority | int | 3 |
| currency code | code | 3 |
| broker ref | str | 14 |
| remarks | str | 120 |

Owner: Reinsurance team.
