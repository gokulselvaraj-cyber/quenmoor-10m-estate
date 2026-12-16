# Amer1Cargo Surveyor

Finance reconciles the amer1cargo surveyor totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1cargo surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| cargo ref | str | 10 |
| insured name | str | 60 |
| line count | int | 5 |
| port of loading | str | 5 |
| container count | int | 5 |
| gross amount | dec | 15 |
| priority | int | 3 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
