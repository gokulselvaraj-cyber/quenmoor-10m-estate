# Gulf Broker Shipment

Every change to a gulf broker shipment is written to the audit table with the user id and a timestamp.
The gulf broker shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| broker ref | str | 12 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| line count | int | 5 |
| contact email | str | 80 |
| created ts | ts | 26 |

Owner: Reinsurance team.
