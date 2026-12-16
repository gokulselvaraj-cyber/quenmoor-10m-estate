# Emea Marine Insured

Underwriting authority limits apply to the emea marine insured; amounts above the limit go to a referral queue.
Finance reconciles the emea marine insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| marine ref | str | 16 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| created by | str | 12 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| status code | code | 3 |
| priority | int | 3 |
| surveyor ref | str | 12 |

Owner: Claims team.
