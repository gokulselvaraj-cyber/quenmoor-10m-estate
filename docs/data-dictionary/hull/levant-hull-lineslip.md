# Levant Hull Lineslip

Finance reconciles the levant hull lineslip totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant hull lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| hull ref | str | 12 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| remarks | str | 120 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
