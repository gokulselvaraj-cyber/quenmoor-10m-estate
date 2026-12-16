# Amer Project Claim

Finance reconciles the amer project claim totals against the ledger at the end of each period.
Every change to a amer project claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| project ref | str | 16 |
| net amount | dec | 15 |
| created by | str | 12 |
| broker ref | str | 14 |
| country code | code | 2 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| priority | int | 3 |

Owner: Claims team.
