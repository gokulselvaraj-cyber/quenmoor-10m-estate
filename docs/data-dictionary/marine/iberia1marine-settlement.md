# Iberia1Marine Settlement

Finance reconciles the iberia1marine settlement totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1marine settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| marine ref | str | 16 |
| priority | int | 3 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| created ts | ts | 26 |

Owner: Operations team.
