# Emea2Fleet Cancellation

Finance reconciles the emea2fleet cancellation totals against the ledger at the end of each period.
Every change to a emea2fleet cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| fleet ref | str | 16 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| status code | code | 3 |

Owner: Operations team.
