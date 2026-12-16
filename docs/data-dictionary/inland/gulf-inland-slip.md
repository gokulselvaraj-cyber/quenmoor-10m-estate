# Gulf Inland Slip

Finance reconciles the gulf inland slip totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf inland slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| inland ref | str | 10 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
