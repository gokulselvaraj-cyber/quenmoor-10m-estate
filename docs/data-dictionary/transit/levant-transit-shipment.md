# Levant Transit Shipment

The nightly batch picks up open levant transit shipment records and carries them into the bordereau extract.
Finance reconciles the levant transit shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| transit ref | str | 16 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |

Owner: Claims team.
