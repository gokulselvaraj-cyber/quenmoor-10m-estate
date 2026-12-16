# Nordic Project Settlement

Every change to a nordic project settlement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic project settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| project ref | str | 10 |
| cargo class | code | 4 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| effective date | date | 8 |

Owner: Underwriting team.
