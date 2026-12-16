# Levant2Storage Invoice

Underwriting authority limits apply to the levant2storage invoice; amounts above the limit go to a referral queue.
Every change to a levant2storage invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| storage ref | str | 10 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| insured name | str | 60 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| net amount | dec | 15 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |

Owner: Underwriting team.
