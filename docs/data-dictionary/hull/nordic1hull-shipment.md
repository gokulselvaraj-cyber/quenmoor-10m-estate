# Nordic1Hull Shipment

The nightly batch picks up open nordic1hull shipment records and carries them into the bordereau extract.
Finance reconciles the nordic1hull shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| hull ref | str | 12 |
| currency code | code | 3 |
| country code | code | 2 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |

Owner: Underwriting team.
