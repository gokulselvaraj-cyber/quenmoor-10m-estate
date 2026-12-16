# Emea Fleet Statement

Finance reconciles the emea fleet statement totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea fleet statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| fleet ref | str | 12 |
| created by | str | 12 |
| vessel name | str | 40 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| status code | code | 3 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| remarks | str | 120 |

Owner: Finance team.
