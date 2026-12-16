# Gulf Transit Shipment

The nightly batch picks up open gulf transit shipment records and carries them into the bordereau extract.
The nightly batch picks up open gulf transit shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| transit ref | str | 10 |
| lien flag | bool | 1 |
| created by | str | 12 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| country code | code | 2 |
| approved flag | bool | 1 |

Owner: Claims team.
