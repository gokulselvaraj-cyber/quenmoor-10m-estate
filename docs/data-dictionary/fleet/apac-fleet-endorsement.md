# Apac Fleet Endorsement

Every change to a apac fleet endorsement is written to the audit table with the user id and a timestamp.
Finance reconciles the apac fleet endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| fleet ref | str | 16 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| contact email | str | 80 |
| currency code | code | 3 |

Owner: Claims team.
