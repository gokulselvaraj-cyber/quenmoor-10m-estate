# Iberia Offshore Condition

Underwriting authority limits apply to the iberia offshore condition; amounts above the limit go to a referral queue.
Every change to a iberia offshore condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| offshore ref | str | 16 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
