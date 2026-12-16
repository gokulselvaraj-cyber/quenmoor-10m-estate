# Emea1Inland Container

Every change to a emea1inland container is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea1inland container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| inland ref | str | 12 |
| broker ref | str | 14 |
| line count | int | 5 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| cargo class | code | 4 |
| created by | str | 12 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |

Owner: Reinsurance team.
