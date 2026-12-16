# Levant Hull Payment

Finance reconciles the levant hull payment totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant hull payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| hull ref | str | 10 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| tax amount | dec | 13 |

Owner: Finance team.
