# Iberia Fleet Container

Finance reconciles the iberia fleet container totals against the ledger at the end of each period.
The nightly batch picks up open iberia fleet container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| fleet ref | str | 16 |
| currency code | code | 3 |
| insured name | str | 60 |
| port of loading | str | 5 |
| container count | int | 5 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| settlement date | date | 8 |

Owner: Finance team.
