# Levant2Inland Commission

Underwriting authority limits apply to the levant2inland commission; amounts above the limit go to a referral queue.
Finance reconciles the levant2inland commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| inland ref | str | 12 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| priority | int | 3 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| status code | code | 3 |
| insured name | str | 60 |
| surveyor ref | str | 12 |

Owner: Operations team.
