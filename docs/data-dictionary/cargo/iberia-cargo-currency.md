# Iberia Cargo Currency

The nightly batch picks up open iberia cargo currency records and carries them into the bordereau extract.
Finance reconciles the iberia cargo currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| cargo ref | str | 16 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| country code | code | 2 |
| settlement date | date | 8 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| container count | int | 5 |
| expiry date | date | 8 |

Owner: Underwriting team.
