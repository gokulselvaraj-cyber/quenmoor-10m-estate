# Baltic1Storage Shipment

The nightly batch picks up open baltic1storage shipment records and carries them into the bordereau extract.
Finance reconciles the baltic1storage shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| storage ref | str | 16 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| insured name | str | 60 |
| effective date | date | 8 |
| peril code | code | 4 |
| contact email | str | 80 |

Owner: Reinsurance team.
