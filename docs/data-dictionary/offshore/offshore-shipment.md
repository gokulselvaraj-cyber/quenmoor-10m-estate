# Offshore Shipment

Finance reconciles the offshore shipment totals against the ledger at the end of each period.
The nightly batch picks up open offshore shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| offshore ref | str | 12 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| currency code | code | 3 |
| line count | int | 5 |
| contact email | str | 80 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| cargo class | code | 4 |

Owner: Claims team.
