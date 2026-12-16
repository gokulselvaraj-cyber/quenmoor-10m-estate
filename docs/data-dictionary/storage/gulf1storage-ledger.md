# Gulf1Storage Ledger

The gulf1storage ledger is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1storage ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| storage ref | str | 16 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| country code | code | 2 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
