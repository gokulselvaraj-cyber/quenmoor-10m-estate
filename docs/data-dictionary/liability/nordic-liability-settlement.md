# Nordic Liability Settlement

Underwriting authority limits apply to the nordic liability settlement; amounts above the limit go to a referral queue.
Finance reconciles the nordic liability settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| liability ref | str | 10 |
| port of discharge | str | 5 |
| created by | str | 12 |
| quantity | int | 9 |
| port of loading | str | 5 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| line count | int | 5 |

Owner: Finance team.
