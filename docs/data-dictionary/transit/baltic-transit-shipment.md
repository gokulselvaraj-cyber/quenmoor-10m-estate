# Baltic Transit Shipment

Every change to a baltic transit shipment is written to the audit table with the user id and a timestamp.
The baltic transit shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| transit ref | str | 12 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| container count | int | 5 |
| cargo class | code | 4 |
| created by | str | 12 |
| net amount | dec | 15 |

Owner: Reinsurance team.
