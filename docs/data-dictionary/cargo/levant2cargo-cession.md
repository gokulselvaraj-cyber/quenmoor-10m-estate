# Levant2Cargo Cession

Underwriting authority limits apply to the levant2cargo cession; amounts above the limit go to a referral queue.
Every change to a levant2cargo cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| cargo ref | str | 12 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
