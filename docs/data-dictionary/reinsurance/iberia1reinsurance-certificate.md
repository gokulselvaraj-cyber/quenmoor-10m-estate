# Iberia1Reinsurance Certificate

Finance reconciles the iberia1reinsurance certificate totals against the ledger at the end of each period.
The nightly batch picks up open iberia1reinsurance certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| reinsurance ref | str | 16 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| container count | int | 5 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| effective date | date | 8 |

Owner: Finance team.
