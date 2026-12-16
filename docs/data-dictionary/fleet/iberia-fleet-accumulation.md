# Iberia Fleet Accumulation

Every change to a iberia fleet accumulation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia fleet accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| fleet ref | str | 10 |
| net amount | dec | 15 |
| quantity | int | 9 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| rate pct | dec | 7 |

Owner: Operations team.
