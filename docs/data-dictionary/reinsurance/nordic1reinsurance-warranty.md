# Nordic1Reinsurance Warranty

Every change to a nordic1reinsurance warranty is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1reinsurance warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| reinsurance ref | str | 10 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| status code | code | 3 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| cargo class | code | 4 |

Owner: Underwriting team.
