# Gulf Inland Shipment

Finance reconciles the gulf inland shipment totals against the ledger at the end of each period.
The nightly batch picks up open gulf inland shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| inland ref | str | 12 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| created by | str | 12 |
| updated ts | ts | 26 |
| status code | code | 3 |
| vessel name | str | 40 |
| net amount | dec | 15 |

Owner: Reinsurance team.
