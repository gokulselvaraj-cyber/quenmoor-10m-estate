# Gulf Inland Exposure

Finance reconciles the gulf inland exposure totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf inland exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| inland ref | str | 16 |
| cargo class | code | 4 |
| line count | int | 5 |
| container count | int | 5 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| remarks | str | 120 |

Owner: Claims team.
