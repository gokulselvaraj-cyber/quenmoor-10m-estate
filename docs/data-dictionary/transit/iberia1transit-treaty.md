# Iberia1Transit Treaty

The nightly batch picks up open iberia1transit treaty records and carries them into the bordereau extract.
Finance reconciles the iberia1transit treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| transit ref | str | 16 |
| line count | int | 5 |
| effective date | date | 8 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |

Owner: Claims team.
