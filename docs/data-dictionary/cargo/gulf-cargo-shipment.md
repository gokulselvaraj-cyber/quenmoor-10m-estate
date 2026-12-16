# Gulf Cargo Shipment

Finance reconciles the gulf cargo shipment totals against the ledger at the end of each period.
Every change to a gulf cargo shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| cargo ref | str | 12 |
| insured name | str | 60 |
| peril code | code | 4 |
| effective date | date | 8 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |

Owner: Underwriting team.
