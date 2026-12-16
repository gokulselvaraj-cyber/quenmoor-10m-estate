# Gulf Storage Rate

Every change to a gulf storage rate is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf storage rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| storage ref | str | 10 |
| created ts | ts | 26 |
| quantity | int | 9 |
| insured name | str | 60 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| net amount | dec | 15 |

Owner: Underwriting team.
