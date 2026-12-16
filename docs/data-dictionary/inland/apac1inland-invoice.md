# Apac1Inland Invoice

Finance reconciles the apac1inland invoice totals against the ledger at the end of each period.
Every change to a apac1inland invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| inland ref | str | 12 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| status code | code | 3 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| contact email | str | 80 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| priority | int | 3 |
| created by | str | 12 |
| effective date | date | 8 |

Owner: Finance team.
