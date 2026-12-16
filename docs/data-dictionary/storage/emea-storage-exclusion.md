# Emea Storage Exclusion

The nightly batch picks up open emea storage exclusion records and carries them into the bordereau extract.
Finance reconciles the emea storage exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| storage ref | str | 12 |
| broker ref | str | 14 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| created by | str | 12 |
| port of discharge | str | 5 |
| settlement date | date | 8 |

Owner: Finance team.
