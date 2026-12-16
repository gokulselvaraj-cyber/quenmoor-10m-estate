# Apac1Liability Payment

The nightly batch picks up open apac1liability payment records and carries them into the bordereau extract.
Finance reconciles the apac1liability payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| liability ref | str | 10 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Underwriting team.
