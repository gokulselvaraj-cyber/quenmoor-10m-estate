# Apac Project Surveyor

Finance reconciles the apac project surveyor totals against the ledger at the end of each period.
Every change to a apac project surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| project ref | str | 10 |
| country code | code | 2 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| net amount | dec | 15 |

Owner: Finance team.
