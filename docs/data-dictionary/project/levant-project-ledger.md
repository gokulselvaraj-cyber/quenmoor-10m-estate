# Levant Project Ledger

The levant project ledger is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant project ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| project ref | str | 16 |
| line count | int | 5 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| port of loading | str | 5 |
| created by | str | 12 |
| cargo class | code | 4 |

Owner: Claims team.
