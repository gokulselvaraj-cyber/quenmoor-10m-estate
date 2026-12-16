# Levant2Offshore Claim

Underwriting authority limits apply to the levant2offshore claim; amounts above the limit go to a referral queue.
Every change to a levant2offshore claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| offshore ref | str | 12 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |

Owner: Operations team.
