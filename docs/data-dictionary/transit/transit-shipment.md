# Transit Shipment

The transit shipment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open transit shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| transit ref | str | 16 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| cargo class | code | 4 |

Owner: Reinsurance team.
