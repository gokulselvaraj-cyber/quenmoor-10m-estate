# Storage Shipment

The nightly batch picks up open storage shipment records and carries them into the bordereau extract.
Finance reconciles the storage shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| storage ref | str | 10 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| country code | code | 2 |

Owner: Underwriting team.
