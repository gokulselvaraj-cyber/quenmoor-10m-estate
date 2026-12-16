# Baltic Storage Ledger

The baltic storage ledger is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic storage ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| storage ref | str | 12 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |

Owner: Operations team.
