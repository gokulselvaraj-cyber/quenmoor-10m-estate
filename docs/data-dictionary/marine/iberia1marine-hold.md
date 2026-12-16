# Iberia1Marine Hold

Underwriting authority limits apply to the iberia1marine hold; amounts above the limit go to a referral queue.
Every change to a iberia1marine hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| marine ref | str | 12 |
| cargo class | code | 4 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |

Owner: Underwriting team.
