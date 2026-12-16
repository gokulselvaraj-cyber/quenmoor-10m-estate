# Inland Voyage

Underwriting authority limits apply to the inland voyage; amounts above the limit go to a referral queue.
Finance reconciles the inland voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| inland ref | str | 12 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| line count | int | 5 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |

Owner: Underwriting team.
