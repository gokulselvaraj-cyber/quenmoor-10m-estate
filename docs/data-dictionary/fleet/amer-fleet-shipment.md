# Amer Fleet Shipment

Finance reconciles the amer fleet shipment totals against the ledger at the end of each period.
The nightly batch picks up open amer fleet shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| fleet ref | str | 16 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| port of loading | str | 5 |

Owner: Reinsurance team.
