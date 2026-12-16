# Levant2Reinsurance Ledger

Underwriting authority limits apply to the levant2reinsurance ledger; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the levant2reinsurance ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| reinsurance ref | str | 10 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| net amount | dec | 15 |
| country code | code | 2 |
| priority | int | 3 |
| container count | int | 5 |

Owner: Underwriting team.
