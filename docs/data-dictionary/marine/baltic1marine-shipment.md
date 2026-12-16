# Baltic1Marine Shipment

The nightly batch picks up open baltic1marine shipment records and carries them into the bordereau extract.
Finance reconciles the baltic1marine shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| marine ref | str | 12 |
| line count | int | 5 |
| country code | code | 2 |
| net amount | dec | 15 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Underwriting team.
