# Emea Project Ledger

Underwriting authority limits apply to the emea project ledger; amounts above the limit go to a referral queue.
The emea project ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| project ref | str | 10 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| country code | code | 2 |
| created by | str | 12 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| expiry date | date | 8 |

Owner: Operations team.
