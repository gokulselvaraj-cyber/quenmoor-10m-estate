# Emea2Storage Referral

Finance reconciles the emea2storage referral totals against the ledger at the end of each period.
The emea2storage referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| storage ref | str | 12 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| expiry date | date | 8 |
| line count | int | 5 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
