# Levant2Marine Warranty

Every change to a levant2marine warranty is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2marine warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| marine ref | str | 16 |
| updated ts | ts | 26 |
| priority | int | 3 |
| rate pct | dec | 7 |
| container count | int | 5 |
| cargo class | code | 4 |
| country code | code | 2 |
| quantity | int | 9 |
| vessel name | str | 40 |

Owner: Reinsurance team.
