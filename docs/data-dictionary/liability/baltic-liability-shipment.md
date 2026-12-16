# Baltic Liability Shipment

The nightly batch picks up open baltic liability shipment records and carries them into the bordereau extract.
Every change to a baltic liability shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| liability ref | str | 16 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| created ts | ts | 26 |
| peril code | code | 4 |
| country code | code | 2 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| container count | int | 5 |
| effective date | date | 8 |

Owner: Reinsurance team.
