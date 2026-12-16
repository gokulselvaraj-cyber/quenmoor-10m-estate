# Baltic1Transit Shipment

The nightly batch picks up open baltic1transit shipment records and carries them into the bordereau extract.
The nightly batch picks up open baltic1transit shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| transit ref | str | 16 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| net amount | dec | 15 |
| status code | code | 3 |
| remarks | str | 120 |

Owner: Operations team.
