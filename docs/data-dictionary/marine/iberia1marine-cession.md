# Iberia1Marine Cession

Finance reconciles the iberia1marine cession totals against the ledger at the end of each period.
Every change to a iberia1marine cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| marine ref | str | 12 |
| quantity | int | 9 |
| cargo class | code | 4 |
| effective date | date | 8 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| insured name | str | 60 |

Owner: Claims team.
