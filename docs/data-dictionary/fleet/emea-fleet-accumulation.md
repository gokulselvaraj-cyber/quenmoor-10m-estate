# Emea Fleet Accumulation

Underwriting authority limits apply to the emea fleet accumulation; amounts above the limit go to a referral queue.
Every change to a emea fleet accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| fleet ref | str | 16 |
| vessel name | str | 40 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| line count | int | 5 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |

Owner: Operations team.
