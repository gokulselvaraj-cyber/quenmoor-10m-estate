# Amer1Fleet Shipment

Finance reconciles the amer1fleet shipment totals against the ledger at the end of each period.
The nightly batch picks up open amer1fleet shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| fleet ref | str | 10 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| container count | int | 5 |

Owner: Finance team.
