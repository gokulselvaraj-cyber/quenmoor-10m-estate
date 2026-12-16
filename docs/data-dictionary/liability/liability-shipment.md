# Liability Shipment

Finance reconciles the liability shipment totals against the ledger at the end of each period.
The nightly batch picks up open liability shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| liability ref | str | 16 |
| quantity | int | 9 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Claims team.
