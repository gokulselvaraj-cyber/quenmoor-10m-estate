# Iberia Storage Insured

Every change to a iberia storage insured is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia storage insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| storage ref | str | 12 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| created by | str | 12 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| quantity | int | 9 |

Owner: Finance team.
