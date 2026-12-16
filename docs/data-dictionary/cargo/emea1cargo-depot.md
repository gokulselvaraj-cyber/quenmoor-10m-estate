# Emea1Cargo Depot

The nightly batch picks up open emea1cargo depot records and carries them into the bordereau extract.
Finance reconciles the emea1cargo depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| cargo ref | str | 12 |
| line count | int | 5 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
