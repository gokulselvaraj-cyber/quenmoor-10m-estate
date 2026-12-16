# Nordic1Storage Condition

Underwriting authority limits apply to the nordic1storage condition; amounts above the limit go to a referral queue.
Finance reconciles the nordic1storage condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| storage ref | str | 12 |
| port of discharge | str | 5 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |

Owner: Operations team.
