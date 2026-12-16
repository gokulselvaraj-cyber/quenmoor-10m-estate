# Apac1Transit Payment

Underwriting authority limits apply to the apac1transit payment; amounts above the limit go to a referral queue.
Finance reconciles the apac1transit payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| transit ref | str | 16 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| container count | int | 5 |
| insured name | str | 60 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
