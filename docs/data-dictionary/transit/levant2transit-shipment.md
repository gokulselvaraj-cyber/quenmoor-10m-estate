# Levant2Transit Shipment

Every change to a levant2transit shipment is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2transit shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| transit ref | str | 16 |
| line count | int | 5 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| status code | code | 3 |

Owner: Reinsurance team.
