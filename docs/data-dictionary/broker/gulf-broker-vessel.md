# Gulf Broker Vessel

Finance reconciles the gulf broker vessel totals against the ledger at the end of each period.
Every change to a gulf broker vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| broker ref | str | 10 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| currency code | code | 3 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| net amount | dec | 15 |

Owner: Operations team.
