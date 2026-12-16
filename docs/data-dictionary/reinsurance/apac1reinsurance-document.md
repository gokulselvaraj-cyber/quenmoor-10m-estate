# Apac1Reinsurance Document

Underwriting authority limits apply to the apac1reinsurance document; amounts above the limit go to a referral queue.
Finance reconciles the apac1reinsurance document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| reinsurance ref | str | 12 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| country code | code | 2 |
| effective date | date | 8 |
| line count | int | 5 |
| remarks | str | 120 |
| net amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
