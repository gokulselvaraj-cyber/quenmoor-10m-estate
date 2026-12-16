# Nordic1Transit Shipment

Finance reconciles the nordic1transit shipment totals against the ledger at the end of each period.
The nightly batch picks up open nordic1transit shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| transit ref | str | 10 |
| gross amount | dec | 15 |
| status code | code | 3 |
| country code | code | 2 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Claims team.
