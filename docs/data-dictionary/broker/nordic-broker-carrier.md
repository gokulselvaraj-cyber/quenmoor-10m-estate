# Nordic Broker Carrier

Finance reconciles the nordic broker carrier totals against the ledger at the end of each period.
Every change to a nordic broker carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| broker ref | str | 12 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| net amount | dec | 15 |

Owner: Operations team.
