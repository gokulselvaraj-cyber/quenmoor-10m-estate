# Iberia Storage Cancellation

The nightly batch picks up open iberia storage cancellation records and carries them into the bordereau extract.
Finance reconciles the iberia storage cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| storage ref | str | 16 |
| line count | int | 5 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| gross amount | dec | 15 |

Owner: Finance team.
