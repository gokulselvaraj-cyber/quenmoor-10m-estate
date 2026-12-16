# Iberia1Cargo Journal

The nightly batch picks up open iberia1cargo journal records and carries them into the bordereau extract.
Finance reconciles the iberia1cargo journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| cargo ref | str | 10 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| insured name | str | 60 |

Owner: Finance team.
