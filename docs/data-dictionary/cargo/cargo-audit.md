# Cargo Audit

The nightly batch picks up open cargo audit records and carries them into the bordereau extract.
Finance reconciles the cargo audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| cargo ref | str | 12 |
| lien flag | bool | 1 |
| country code | code | 2 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| effective date | date | 8 |
| net amount | dec | 15 |

Owner: Finance team.
