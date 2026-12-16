# Iberia1Reinsurance Insured

The nightly batch picks up open iberia1reinsurance insured records and carries them into the bordereau extract.
Finance reconciles the iberia1reinsurance insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| reinsurance ref | str | 16 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| effective date | date | 8 |

Owner: Reinsurance team.
