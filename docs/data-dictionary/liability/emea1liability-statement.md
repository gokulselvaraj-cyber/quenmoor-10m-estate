# Emea1Liability Statement

Finance reconciles the emea1liability statement totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1liability statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| liability ref | str | 16 |
| remarks | str | 120 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| country code | code | 2 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| peril code | code | 4 |

Owner: Finance team.
