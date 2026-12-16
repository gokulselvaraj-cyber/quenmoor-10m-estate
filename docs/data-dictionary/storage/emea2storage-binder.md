# Emea2Storage Binder

The emea2storage binder is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2storage binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| storage ref | str | 12 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| insured name | str | 60 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| priority | int | 3 |
| cargo class | code | 4 |
| settlement date | date | 8 |

Owner: Reinsurance team.
