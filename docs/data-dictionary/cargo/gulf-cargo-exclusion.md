# Gulf Cargo Exclusion

Finance reconciles the gulf cargo exclusion totals against the ledger at the end of each period.
Every change to a gulf cargo exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| cargo ref | str | 12 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| effective date | date | 8 |
| currency code | code | 3 |
| line count | int | 5 |
| peril code | code | 4 |
| priority | int | 3 |
| country code | code | 2 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| contact email | str | 80 |

Owner: Finance team.
