# Gulf Inland Currency

Every change to a gulf inland currency is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf inland currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| inland ref | str | 16 |
| status code | code | 3 |
| quantity | int | 9 |
| insured name | str | 60 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| created by | str | 12 |

Owner: Claims team.
