# Gulf Reinsurance Quote

Every change to a gulf reinsurance quote is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf reinsurance quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| reinsurance ref | str | 12 |
| peril code | code | 4 |
| expiry date | date | 8 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| remarks | str | 120 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |

Owner: Operations team.
