# Project Premium

Underwriting authority limits apply to the project premium; amounts above the limit go to a referral queue.
Finance reconciles the project premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| project ref | str | 10 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |

Owner: Finance team.
