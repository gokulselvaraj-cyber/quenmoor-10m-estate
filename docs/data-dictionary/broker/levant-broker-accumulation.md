# Levant Broker Accumulation

Every change to a levant broker accumulation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant broker accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| broker ref | str | 16 |
| status code | code | 3 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| country code | code | 2 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| line count | int | 5 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
