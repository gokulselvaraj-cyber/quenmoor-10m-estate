# Emea Project Shipment

Every change to a emea project shipment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea project shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| project ref | str | 10 |
| line count | int | 5 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| created by | str | 12 |
| effective date | date | 8 |

Owner: Operations team.
