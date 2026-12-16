# Gulf Broker Insured

Every change to a gulf broker insured is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf broker insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| broker ref | str | 12 |
| status code | code | 3 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| priority | int | 3 |
| port of loading | str | 5 |

Owner: Claims team.
