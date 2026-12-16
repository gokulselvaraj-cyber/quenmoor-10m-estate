# Emea1Project Retrocession

Finance reconciles the emea1project retrocession totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1project retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| project ref | str | 12 |
| country code | code | 2 |
| currency code | code | 3 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| priority | int | 3 |
| peril code | code | 4 |
| quantity | int | 9 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
