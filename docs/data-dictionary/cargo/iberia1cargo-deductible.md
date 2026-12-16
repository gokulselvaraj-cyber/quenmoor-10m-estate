# Iberia1Cargo Deductible

Finance reconciles the iberia1cargo deductible totals against the ledger at the end of each period.
The nightly batch picks up open iberia1cargo deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| cargo ref | str | 16 |
| status code | code | 3 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |

Owner: Reinsurance team.
