# Nordic Marine Slip

Every change to a nordic marine slip is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic marine slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| marine ref | str | 12 |
| remarks | str | 120 |
| expiry date | date | 8 |
| country code | code | 2 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| priority | int | 3 |
| settlement date | date | 8 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| broker ref | str | 14 |

Owner: Finance team.
