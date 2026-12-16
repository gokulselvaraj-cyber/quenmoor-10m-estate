# Iberia Reinsurance Treaty

The nightly batch picks up open iberia reinsurance treaty records and carries them into the bordereau extract.
Finance reconciles the iberia reinsurance treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| reinsurance ref | str | 12 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| priority | int | 3 |
| broker ref | str | 14 |
| peril code | code | 4 |

Owner: Underwriting team.
