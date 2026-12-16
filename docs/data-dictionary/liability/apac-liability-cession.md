# Apac Liability Cession

The nightly batch picks up open apac liability cession records and carries them into the bordereau extract.
Finance reconciles the apac liability cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| liability ref | str | 16 |
| remarks | str | 120 |
| line count | int | 5 |
| peril code | code | 4 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| currency code | code | 3 |

Owner: Underwriting team.
