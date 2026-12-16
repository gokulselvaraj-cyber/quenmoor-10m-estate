# Apac Cargo Ledger

The apac cargo ledger is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac cargo ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| cargo ref | str | 12 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| priority | int | 3 |
| port of loading | str | 5 |

Owner: Operations team.
