# Offshore Treaty

Finance reconciles the offshore treaty totals against the ledger at the end of each period.
Underwriting authority limits apply to the offshore treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| offshore ref | str | 10 |
| created ts | ts | 26 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| created by | str | 12 |
| quantity | int | 9 |
| country code | code | 2 |
| voyage ref | str | 16 |

Owner: Underwriting team.
