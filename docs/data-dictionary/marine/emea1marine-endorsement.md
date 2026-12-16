# Emea1Marine Endorsement

Finance reconciles the emea1marine endorsement totals against the ledger at the end of each period.
Every change to a emea1marine endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| marine ref | str | 16 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| currency code | code | 3 |
| vessel name | str | 40 |
| insured name | str | 60 |
| net amount | dec | 15 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| quantity | int | 9 |

Owner: Underwriting team.
