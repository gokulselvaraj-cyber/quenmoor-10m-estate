# Nordic1Storage Shipment

The nightly batch picks up open nordic1storage shipment records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1storage shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| storage ref | str | 12 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| quantity | int | 9 |
| line count | int | 5 |
| contact email | str | 80 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
