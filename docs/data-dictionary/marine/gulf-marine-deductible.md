# Gulf Marine Deductible

Every change to a gulf marine deductible is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf marine deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| marine ref | str | 16 |
| status code | code | 3 |
| remarks | str | 120 |
| quantity | int | 9 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| line count | int | 5 |

Owner: Reinsurance team.
