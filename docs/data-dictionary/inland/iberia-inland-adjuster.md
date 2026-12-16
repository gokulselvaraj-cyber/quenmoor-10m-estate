# Iberia Inland Adjuster

Every change to a iberia inland adjuster is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia inland adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| inland ref | str | 12 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| broker ref | str | 14 |
| updated ts | ts | 26 |

Owner: Finance team.
