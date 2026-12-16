# Apac Reinsurance Shipment

Every change to a apac reinsurance shipment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac reinsurance shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| reinsurance ref | str | 12 |
| gross amount | dec | 15 |
| created by | str | 12 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| remarks | str | 120 |

Owner: Underwriting team.
