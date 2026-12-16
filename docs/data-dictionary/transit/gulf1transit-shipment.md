# Gulf1Transit Shipment

Finance reconciles the gulf1transit shipment totals against the ledger at the end of each period.
Every change to a gulf1transit shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| transit ref | str | 10 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| created by | str | 12 |
| voyage ref | str | 16 |
| container count | int | 5 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| country code | code | 2 |

Owner: Operations team.
