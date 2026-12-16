# Gulf1Marine Currency

Finance reconciles the gulf1marine currency totals against the ledger at the end of each period.
The gulf1marine currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| marine ref | str | 12 |
| cargo class | code | 4 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| country code | code | 2 |
| broker ref | str | 14 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| expiry date | date | 8 |

Owner: Claims team.
