# Baltic1Broker Inspection

Finance reconciles the baltic1broker inspection totals against the ledger at the end of each period.
Every change to a baltic1broker inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| broker ref | str | 16 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| created by | str | 12 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| effective date | date | 8 |
| expiry date | date | 8 |

Owner: Finance team.
